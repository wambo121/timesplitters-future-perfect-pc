"""The worker slot that keeps cache saves off the drawing thread."""
import os
from pathlib import Path
import subprocess
from native_compiler import native_compiler

ROOT=Path(__file__).resolve().parents[2]


def test_background_job(tmp_path):
    compiler,env=native_compiler(tmp_path)
    source=ROOT/'tests/graphics/background_job.c'
    exe=tmp_path/('job.exe' if os.name=='nt' else 'job')
    include=str(ROOT/'src')
    command=([compiler,'/nologo','/std:c11','/W4','/WX','/I'+include,str(source),'/Fe:'+str(exe)] if os.name=='nt' else
             [compiler,'-std=gnu11','-Wall','-Wextra','-Werror','-pthread','-I'+include,str(source),'-o',str(exe)])
    built=subprocess.run(command,cwd=tmp_path,env=env,capture_output=True,text=True,timeout=60)
    assert built.returncode==0,built.stdout+built.stderr
    result=subprocess.run([str(exe)],capture_output=True,text=True,timeout=30)
    assert result.returncode==0 and 'PASS:' in result.stdout,result.stdout+result.stderr


def test_pipeline_cache_is_saved_off_the_drawing_thread():
    text=(ROOT/'external/ts3FPrecomp/src/d3d/rhi_vulkan.c').read_text(encoding='utf-8')
    find=text[text.index('static Pipe *find_pipeline(void)'):]
    assert 'tsfp_job_start(&g_pcache_job, pcache_save)' in find[:find.index('\n}\n')]
    # The worker must be finished before the cache it reads is destroyed.
    stop=text.index('tsfp_job_wait(&g_pcache_job);')
    assert stop < text.index('vkDestroyPipelineCache(',stop) < text.index('vkDestroyDevice(',stop)
