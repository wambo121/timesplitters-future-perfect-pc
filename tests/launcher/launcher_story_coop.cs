// Release source contract of the optional co-op edition. No network or game files.
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Net;
using System.Net.Http;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using TimeSplitters.Launcher;

public static class LauncherStoryCoopChecks
{
    static int passed;
    static void Need(bool value,string reason) {if(!value)throw new Exception("Co-op edition: "+reason);}
    static void Test(string name,Action body) {body();passed++;Console.WriteLine("PASS "+name);}
    sealed class Handler : HttpMessageHandler {
        public readonly List<string> Requests=new List<string>();public string Body;
        protected override Task<HttpResponseMessage> SendAsync(HttpRequestMessage request,CancellationToken token)
        {Requests.Add(request.RequestUri.AbsoluteUri);return Task.FromResult(new HttpResponseMessage(HttpStatusCode.OK){Content=new StringContent(Body)});}
    }
    static object Record(string tag)
    {
        string name="TimeSplitters-Future-Perfect-PC-"+tag+"-windows-x64.zip";
        return new {tag_name=tag,prerelease=true,draft=false,body="",assets=new[]{new {name=name,state="uploaded",size=100,digest="sha256:"+new string('a',64),
            browser_download_url="https://github.com/wambo121/timesplitters-future-perfect-pc/releases/download/"+tag+"/"+name}}};
    }
    static bool Allowed(string url) {try{ReleaseClient.ValidateDownloadUrl(url);return true;}catch(InvalidDataException){return false;}}
    public static int Run()
    {
        Exception failure=null;var thread=new Thread(()=>{try{RunCore();}catch(Exception ex){failure=ex;}});
        thread.SetApartmentState(ApartmentState.STA);thread.IsBackground=true;thread.Start();
        Need(thread.Join(60000),"timed out");if(failure!=null)throw failure;
        Console.WriteLine("PASS: "+passed+" co-op edition checks.");return 0;
    }
    static void RunCore()
    {
        const string fork="https://github.com/wambo121/timesplitters-future-perfect-pc/releases/download/";
        const string upstream="https://github.com/TheDoffman/timesplitters-future-perfect-pc/releases/download/";
        string root=Path.Combine(Path.GetTempPath(),"tsfp-coop-"+Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(Path.Combine(root,".launcher"));
        try {
            Test("an earlier Stable choice still finds the newest co-op build",()=>{
                File.WriteAllText(Path.Combine(root,".launcher","preferences.json"),"{\"game_channel\":\"stable\",\"preview\":false}");
                Need(GameChannels.Read(root)=="story-coop","saved Stable hides co-op builds");
                var handler=new Handler{Body=Json.Encode(new[]{Record("v0.7.2-story-coop-beta.99"),Record("v0.7.2-story-coop-beta.102"),Record("v0.7.2-story-coop-beta.101")})};
                using(var client=new ReleaseClient(handler)) {
                    var release=client.Check(GameChannels.Read(root),CancellationToken.None).GetAwaiter().GetResult();
                    Need(release!=null && release.Tag=="v0.7.2-story-coop-beta.102","newest build not selected");
                    Need(GameChannels.CanInstall(release,"v0.7.2-story-coop-beta.101"),"update from beta.101 not offered");
                    Need(GameChannels.CanInstall(release,"v0.7.2"),"switch from the Stable game not offered");
                    Need(client.CheckLauncher(false,CancellationToken.None).GetAwaiter().GetResult()==null,"launcher replacement offered");
                }
                Need(handler.Requests.Count>0 && handler.Requests.All(u=>u.StartsWith("https://api.github.com/repos/wambo121/timesplitters-future-perfect-pc/releases",StringComparison.Ordinal)),"wrong release source");
            });
            Test("downloads accept fork releases and only the upstream texture pack",()=>{
                Need(Allowed(fork+"v0.7.2-story-coop-beta.102/a.zip"),"fork release rejected");
                Need(!Allowed(upstream+"v0.7.2/a.zip"),"upstream game accepted");
                Need(!Allowed(upstream+"launcher-v1.8.5/a.zip"),"upstream launcher accepted");
                Need(Allowed(upstream+"textures-v0.2.0-beta.1/textures-001.zip"),"texture pack rejected");
                Need(TextureDownload.ManifestUrl.Contains("/TheDoffman/"),"wrong texture manifest");
            });
            Test("co-op test builds write the co-op trace into the session log",()=>{
                string install=Path.Combine(root,"trace");Directory.CreateDirectory(install);
                Need(GameSettings.StartInfo(install).EnvironmentVariables["TSFP_STORY_TRACE"]=="1","co-op trace missing from launch");
            });
#if STORY_COOP_EDITION
            Test("recordings stay off until a folder is chosen and carry only co-op lines",()=>{
                string install=Path.Combine(root,"record"),shared=Path.Combine(root,"shared"),logs=Path.Combine(install,"Logs");
                Directory.CreateDirectory(logs);Directory.CreateDirectory(shared);
                string body="[PC-NET] session on 192.168.1.20\r\n[PC-STORY-REC] v=1 ms=5 role=1 p0=1.00,2.00,3.00,4.0,5.0,6.0,25,2\r\n"+
                    "[PC-STORY-LOAD] peer 10.0.0.7 joined\r\n[PC-STORY-LOAD] C:\\Users\\Someone\\x\r\n[FPS] t= 5.0s 144.0 fps\r\ninvite=ABCD-EFGH\r\n";
                File.WriteAllText(Path.Combine(logs,"20200101-000000-000.err"),body);
                Need(GameSettings.StartInfo(install).EnvironmentVariables["TSFP_STORY_RECORD"]=="0","recording without consent");
                Need(PlayRecordings.Sync(install)==0,"copied without a folder");
                PlayRecordings.SetFolder(install,shared);
                Need(GameSettings.StartInfo(install).EnvironmentVariables["TSFP_STORY_RECORD"]=="1","recording not started");
                Need(PlayRecordings.Sync(install)==0,"an older match was copied");
                File.WriteAllText(Path.Combine(logs,"29990101-000000-000.err"),body);
                File.WriteAllText(Path.Combine(logs,"29990101-000001-000.err"),"[PC-STORY-LOAD] no recording\r\n");
                Need(PlayRecordings.Sync(install)==1 && PlayRecordings.Sync(install)==0,"copy count");
                string[] files=Directory.GetFiles(shared);Need(files.Length==1 && files[0].EndsWith(".log",StringComparison.Ordinal),"unexpected files");
                string text=File.ReadAllText(files[0]);
                Need(text.Contains("[PC-STORY-REC] v=1") && text.Contains("144.0 fps") && text.Contains("peer x.x.x.x joined"),"co-op lines missing");
                Need(!text.Contains("192.168") && !text.Contains("10.0.0.7") && !text.Contains("Someone") && !text.Contains("ABCD"),"private text copied");
                Directory.Delete(shared,true);File.WriteAllText(Path.Combine(logs,"29990101-000002-000.err"),body);
                Need(PlayRecordings.Sync(install)==0,"missing folder");Directory.CreateDirectory(shared);
                Need(PlayRecordings.Sync(install)==2,"missed matches not caught up");
                var page=new RecordingsPage(install,false);Need(page.Stop.IsEnabled && page.State.Text.Contains(shared),"page state");
                page.Stop.RaiseEvent(new RoutedEventArgs(System.Windows.Controls.Primitives.ButtonBase.ClickEvent));
                Need(!PlayRecordings.Enabled(install) && !page.Stop.IsEnabled,"recording did not stop");
            });
            Test("problem reports are copied once with a picture and only report lines",()=>{
                string install=Path.Combine(root,"report"),shared=Path.Combine(root,"reports-shared"),reports=Path.Combine(install,"Logs","reports");
                Directory.CreateDirectory(install);
                Need(String.Equals(GameSettings.StartInfo(install).EnvironmentVariables["TSFP_REPORT_DIR"],reports,StringComparison.OrdinalIgnoreCase),"report folder missing from launch");
                Directory.CreateDirectory(shared);PlayRecordings.SetFolder(install,shared);
                Need(PlayRecordings.SyncReports(install)==0,"copied without reports");
                string body="[PC-REPORT] v=1 id=0000ABCD by=me\n[PC-STORY-REC] v=1 ms=5 role=1\n[PC-REPORT] peer 10.0.0.7\n[PC-REPORT] C:\\Users\\Someone\\x\ninvite=ABCD-EFGH\n";
                // A 1x1 24-bit picture, as the game writes it.
                byte[] bmp=new byte[58];bmp[0]=(byte)'B';bmp[1]=(byte)'M';bmp[2]=58;bmp[10]=54;bmp[14]=40;bmp[18]=1;bmp[22]=1;bmp[26]=1;bmp[28]=24;bmp[56]=200;
                Action<string,byte[]> add=(name,picture)=>{
                    string folder=Path.Combine(reports,name);Directory.CreateDirectory(folder);
                    File.WriteAllText(Path.Combine(folder,"report.txt"),body);if(picture!=null)File.WriteAllBytes(Path.Combine(folder,"screen.bmp"),picture);
                };
                add("20200101-000000-000-0000ABCD",bmp);add("notes",bmp);
                Need(PlayRecordings.SyncReports(install)==0,"an older or foreign folder was copied");
                add("29990101-000000-000-0000ABCD",bmp);
                Need(PlayRecordings.SyncReports(install)==1 && PlayRecordings.SyncReports(install)==0,"copy count");
                string copy=Directory.GetDirectories(shared).Single();
                Need(Path.GetFileName(copy).StartsWith("tsfp-report-29990101-000000-000-0000ABCD-",StringComparison.Ordinal),"wrong name "+copy);
                byte[] png=File.ReadAllBytes(Path.Combine(copy,"screen.png"));Need(png.Length>8 && png[0]==0x89 && png[1]==(byte)'P',"picture not converted");
                string text=File.ReadAllText(Path.Combine(copy,"report.txt"));
                Need(text.Contains("id=0000ABCD") && text.Contains("[PC-STORY-REC]") && text.Contains("peer x.x.x.x"),"report lines missing");
                Need(!text.Contains("10.0.0.7") && !text.Contains("Someone") && !text.Contains("EFGH"),"private text copied");
                // An unfinished report and a broken picture still deliver their text.
                add("29990101-000001-000-0000ABCE.part",new byte[] {1,2,3});
                Need(PlayRecordings.SyncReports(install)==1 && PlayRecordings.SyncReports(install)==0,"unfinished report");
                copy=Directory.GetDirectories(shared).Single(d=>d.EndsWith("-incomplete",StringComparison.Ordinal));
                Need(File.Exists(Path.Combine(copy,"report.txt")) && !File.Exists(Path.Combine(copy,"screen.png")),"broken picture");
                Directory.Delete(shared,true);Need(PlayRecordings.SyncReports(install)==0,"missing folder");
                Directory.CreateDirectory(shared);Need(PlayRecordings.SyncReports(install)==2,"missed reports not caught up");
                Need(Directory.GetDirectories(shared).All(d=>!d.EndsWith(".part",StringComparison.Ordinal)),"partial copy left");
                PlayRecordings.SetFolder(install,"");add("29990101-000002-000-0000ABCF",bmp);
                Need(PlayRecordings.SyncReports(install)==0,"copied after recording stopped");
            });
#endif
            Test("the update picker has no dead Stable choice",()=>{
                var picker=new GameChannelPickerPage();picker.SetReleases(new Release[0],"stable","beta");
                Need(picker.Selected=="story-coop" && picker.View.Visibility==Visibility.Collapsed,"channel choice visible");
                var menu=new GameVersionMenuPage();menu.ShowMain();
                Need(!menu.View.Children.OfType<Button>().Any(b=>System.Windows.Automation.AutomationProperties.GetName(b).StartsWith("Stable",StringComparison.Ordinal)),"Stable row visible");
            });
        } finally {Directory.Delete(root,true);}
    }
}
