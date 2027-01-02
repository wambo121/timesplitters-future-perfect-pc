"""The Vulkan trace stays off for the whole length of a long match."""
import os
import subprocess
from pathlib import Path
from native_compiler import native_compiler
ROOT=Path(__file__).resolve().parents[2]

def test_trace_limit_survives_more_draws_than_an_int_counts(tmp_path):
    compiler,env=native_compiler(tmp_path)
    text=(ROOT/'external/ts3FPrecomp/src/d3d/rhi_vulkan.c').read_text()
    start=text.index('static int env_on(');end=text.index('static int create_instance(',start)
    source=tmp_path/'trace.c'
    # Reached after about 90 minutes at 144 FPS: every later bind was logged.
    source.write_text('#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n'+text[start:end]+'''
int main(int argc,char **argv)
{
    unsigned long long i,on=0,calls=2147483648ull+1000ull;
    (void)argv;
    for(i=0;i<calls;i++) on+=trace_on()!=0;
    printf("%llu\\n",on);
    return argc>1;
}
''')
    exe=tmp_path/('trace.exe' if os.name=='nt' else 'trace')
    command=([compiler,'/nologo','/std:c11','/O2','/D_CRT_SECURE_NO_WARNINGS',str(source),'/Fe:'+str(exe)]
             if os.name=='nt' else [compiler,'-std=c11','-O2','-fwrapv',str(source),'-o',str(exe)])
    result=subprocess.run(command,cwd=tmp_path,env=env,capture_output=True,text=True,timeout=60)
    assert result.returncode==0,result.stdout+result.stderr
    for value,expected in ((None,0),('1',400),('7',7)):
        run={k:v for k,v in env.items() if k!='RECOMP_VK_TRACE'}
        if value:run['RECOMP_VK_TRACE']=value
        result=subprocess.run([str(exe)],cwd=tmp_path,env=run,capture_output=True,text=True,timeout=60)
        assert int(result.stdout)==expected
