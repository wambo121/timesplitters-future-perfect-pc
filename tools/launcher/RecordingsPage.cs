#if STORY_COOP_EDITION && !MACOS && !LINUX
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media.Imaging;

namespace TimeSplitters.Launcher
{
    // Optional co-op play recordings. Nothing is recorded or copied until the
    // player picks a folder here. Only known co-op and frame-rate lines leave the
    // session log: no invitations, addresses, paths, names, saves or crash dumps.
    public static class PlayRecordings
    {
        const string Settings=".launcher/recordings.json",Mark="[PC-STORY-REC]";
        const string TagFormat="yyyyMMdd-HHmmss-fff";
        static readonly Regex allowed=new Regex(@"^\s*\[(?:PC-STORY(?:-[A-Z]+)*|PC-REPORT|DEVELOPER|FPS)\]",RegexOptions.CultureInvariant);
        static readonly Regex address=new Regex(@"(?<![\d.])\d{1,3}(?:\.\d{1,3}){3}(?![\d.])",RegexOptions.CultureInvariant);
        static readonly Regex path=new Regex(@"[A-Za-z]:[\\/]|\\\\|/home/|/Users/",RegexOptions.CultureInvariant|RegexOptions.IgnoreCase);
        static readonly Regex tagName=new Regex(@"^\d{8}-\d{6}-\d{3}$",RegexOptions.CultureInvariant);
        static readonly Regex reportName=new Regex(@"^(\d{8}-\d{6}-\d{3}-[0-9A-F]{8})(\.part)?$",RegexOptions.CultureInvariant);
        static readonly Regex deviceName=new Regex(@"^[0-9a-f]{6}$",RegexOptions.CultureInvariant);

        static string Value(string root,string key)
        {
            try {
                object value;string file=Core.PathIn(root,Settings);
                return File.Exists(file) && Json.Object(File.ReadAllText(file)).TryGetValue(key,out value)?value as string??"":"";
            } catch(Exception) {return "";}
        }
        public static string Folder(string root) {return Value(root,"folder");}
        public static bool Enabled(string root) {return Folder(root).Length>0;}
        public static void SetFolder(string root,string folder)
        {
            string file=Core.PathIn(root,Settings),device=Value(root,"device");
            if(!deviceName.IsMatch(device))device=Guid.NewGuid().ToString("N").Substring(0,6);
            Directory.CreateDirectory(Path.GetDirectoryName(file));
            // Matches played before the choice stay on this computer.
            string temporary=file+".tmp";
            File.WriteAllText(temporary,Json.Encode(new Dictionary<string,object> {{"folder",folder??""},{"device",device},
                {"since",DateTime.Now.ToString(TagFormat,CultureInfo.InvariantCulture)}}));
            if(File.Exists(file))Core.AtomicReplace(temporary,file);else File.Move(temporary,file);
        }
        public static string Line(string text)
        {
            if(text==null || text.Length>4096 || !allowed.IsMatch(text) || path.IsMatch(text))return null;
            return address.Replace(text,"x.x.x.x");
        }
        // Copies every finished recording the folder lacks, so a folder that was
        // unavailable after one match is caught up after the next one.
        public static int Sync(string root)
        {
            string folder=Folder(root),device=Value(root,"device"),since=Value(root,"since");
            if(folder.Length==0 || !deviceName.IsMatch(device) || !tagName.IsMatch(since) || !Directory.Exists(folder))return 0;
            string logs=Core.PathIn(root,"Logs");if(!Directory.Exists(logs))return 0;
            int copied=0;
            foreach(string source in Directory.GetFiles(logs,"*.err").OrderBy(f=>f,StringComparer.Ordinal)) {
                string tag=Path.GetFileNameWithoutExtension(source);
                if(!tagName.IsMatch(tag) || String.CompareOrdinal(tag,since)<0)continue;
                string target=Path.Combine(folder,"tsfp-coop-"+tag+"-"+device+".log");
                if(File.Exists(target) || !Recorded(source))continue;
                string partial=target+".part";
                try {
                    CopyLines(source,partial);
                    File.Move(partial,target);copied++;
                } finally {if(File.Exists(partial))File.Delete(partial);}
            }
            return copied;
        }
        static void CopyLines(string source,string target)
        {
            using(var reader=new StreamReader(new FileStream(source,FileMode.Open,FileAccess.Read,FileShare.ReadWrite),Encoding.UTF8))
            using(var writer=new StreamWriter(target,false,new UTF8Encoding(false))) {
                string text;while((text=reader.ReadLine())!=null) {text=Line(text);if(text!=null)writer.WriteLine(text);}
            }
        }
        // The game writes one folder per problem report (F8) and has ended here,
        // so a folder still marked .part will not be finished any more.
        public static int SyncReports(string root)
        {
            string folder=Folder(root),device=Value(root,"device"),since=Value(root,"since");
            if(folder.Length==0 || !deviceName.IsMatch(device) || !tagName.IsMatch(since) || !Directory.Exists(folder))return 0;
            string reports=Core.PathIn(root,"Logs/reports");if(!Directory.Exists(reports))return 0;
            int copied=0;
            foreach(string source in Directory.GetDirectories(reports).OrderBy(d=>d,StringComparer.Ordinal)) {
                Match name=reportName.Match(Path.GetFileName(source));string values=Path.Combine(source,"report.txt");
                if(!name.Success || String.CompareOrdinal(name.Groups[1].Value,since)<0 || !File.Exists(values))continue;
                string target=Path.Combine(folder,"tsfp-report-"+name.Groups[1].Value+"-"+device+(name.Groups[2].Success?"-incomplete":""));
                if(Directory.Exists(target))continue;
                string partial=target+".part";
                try {
                    Directory.CreateDirectory(partial);CopyLines(values,Path.Combine(partial,"report.txt"));
                    string image=Path.Combine(partial,"screen.png");
                    // A missing or damaged picture must not hold back the values.
                    try {Picture(Path.Combine(source,"screen.bmp"),image);}
                    catch(Exception) {if(File.Exists(image))File.Delete(image);}
                    Directory.Move(partial,target);copied++;
                } finally {if(Directory.Exists(partial))Directory.Delete(partial,true);}
            }
            return copied;
        }
        static void Picture(string source,string target)
        {
            using(var input=File.OpenRead(source)) {
                var encoder=new PngBitmapEncoder();
                encoder.Frames.Add(BitmapFrame.Create(BitmapDecoder.Create(input,BitmapCreateOptions.PreservePixelFormat,BitmapCacheOption.OnLoad).Frames[0]));
                using(var output=File.Create(target))encoder.Save(output);
            }
        }
        static bool Recorded(string source)
        {
            using(var reader=new StreamReader(new FileStream(source,FileMode.Open,FileAccess.Read,FileShare.ReadWrite),Encoding.UTF8)) {
                string text;while((text=reader.ReadLine())!=null)if(text.StartsWith(Mark,StringComparison.Ordinal))return true;
            }
            return false;
        }
    }
    public sealed class RecordingsPage
    {
        public readonly StackPanel View=new StackPanel {Margin=new Thickness(0,16,0,0)};
        public readonly Button Choose=new Button {Content="Choose folder",Margin=new Thickness(0,0,10,0)},Stop=new Button {Content="Stop recording"};
        public readonly TextBlock State=PageTheme.Text("",13);
        public Func<string> PickFolder;
        readonly string root;
        public RecordingsPage(string root,bool preview)
        {
            this.root=root;
            var section=PageTheme.Section(View,"Co-op recordings","Choose a folder, for example a OneDrive folder you share with your co-op partner. After each online Story match the launcher saves a recording there: positions, health, weapons, checkpoints and co-op events. Invitation codes, network addresses, names and saves are never included. Problem reports (F8) also include a screenshot, which can show player names or chat.");
            State.TextWrapping=TextWrapping.Wrap;State.Margin=new Thickness(0,8,0,12);section.Children.Add(State);
            var row=new StackPanel {Orientation=Orientation.Horizontal};PageTheme.Secondary(Choose);PageTheme.Secondary(Stop);
            row.Children.Add(Choose);row.Children.Add(Stop);section.Children.Add(row);
            Choose.Click+=(s,e)=> {
                if(preview || PickFolder==null)return;
                string folder=PickFolder();if(folder==null)return;
                try {PlayRecordings.SetFolder(root,folder);Reload();}
                catch(Exception ex) {State.Text="The folder could not be saved ("+ex.GetType().Name+"). Nothing changed.";}
            };
            Stop.Click+=(s,e)=> {
                if(preview)return;
                try {PlayRecordings.SetFolder(root,"");Reload();}
                catch(Exception ex) {State.Text="Recording could not be stopped ("+ex.GetType().Name+"). Nothing changed.";}
            };
            Reload();
        }
        public void Reload()
        {
            string folder=PlayRecordings.Folder(root);Stop.IsEnabled=folder.Length>0;
            State.Text=folder.Length==0?"Recording is off.":Directory.Exists(folder)?"Recording is on. Folder: "+folder:"Recording is on, but this folder is not available: "+folder+". Matches are copied once it is back.";
        }
    }
}
#endif
