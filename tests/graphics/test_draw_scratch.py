"""Reusable per-draw staging memory keeps the old allocation semantics."""


import os
from pathlib import Path
import subprocess
from native_compiler import native_compiler

ROOT=Path(__file__).resolve().parents[2]


def test_draw_scratch(tmp_path):
    compiler,env=native_compiler(tmp_path)
    source=ROOT/'tests/graphics/draw_scratch.c'
    exe=tmp_path/('scratch.exe' if os.name=='nt' else 'scratch')
    include=str(ROOT/'src')
    command=([compiler,'/nologo','/std:c11','/O2','/I'+include,str(source),'/Fe:'+str(exe)] if os.name=='nt' else
             [compiler,'-std=c11','-O2','-I'+include,str(source),'-o',str(exe)])
    built=subprocess.run(command,cwd=tmp_path,env=env,capture_output=True,text=True,timeout=60)
    assert built.returncode==0,built.stdout+built.stderr
    result=subprocess.run([str(exe)],capture_output=True,text=True,timeout=30)
    assert result.returncode==0 and 'PASS:' in result.stdout,result.stdout+result.stderr


def test_draw_path_has_no_per_draw_heap_calls():
    for name in ('hle/hle_d3d8.c','hle/hle_d3d8_vertex.c'):
        text=(ROOT/'external/ts3FPrecomp/src'/name).read_text(encoding='utf-8')
        assert 'calloc(' not in text and 'free(expanded)' not in text and 'free(gathered)' not in text
