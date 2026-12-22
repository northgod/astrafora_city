"""Stage the optional character pass against this build's own city sources.

No edits to the live environment renderer. Fail before compilation on an
unknown hook instead of silently drawing an incomplete pass.
"""
from pathlib import Path
import argparse
import os
import re
import stat


def insert(text, key, replacement):
    if text.count(key) != 1:
        raise ValueError("City source changed at " + key[:72])
    return text.replace(key, replacement)


def host(src):
    hook = "int wmain(int argc,wchar_t** argv){"
    src = insert(src, hook, '#include "stage.hpp"\n' + hook)
    hook = '        if(mode==L"--hues"&&argc==2&&!previousTown)'
    if '        else if(mode==L"--hues"&&argc==2&&!previousTown)' in src:
        hook = '        if(runRecentStudies(mode,argc,argv)){release();CoUninitialize();return 0;}'
    # Insert after scene startup, before the regular command dispatcher.
    return insert(src, hook, '''        if(mode==L"--actors"){
            scarlet_actor::run(argc,argv);release();CoUninitialize();return 0;
        }
''' + hook)


def device(src):
    key = "template<bool architecture=false>\nD int trace("
    legacy = key not in src
    if legacy:
        key = "D int trace(const Geo& geo,V a,V d,float& t,bool any=false,unsigned *botany=nullptr){"
    src = insert(src, key, '#include "device.cuh"\n' + key)
    key = "    int stack[48],sp=0,id=0,hit=-1;"
    guard = "{" if legacy else "if constexpr(!architecture){"
    src = insert(src, key, '''    // Only boolean shadow rays can terminate without a city triangle.
    ''' + guard + '''
        if(any && scarlet_actor::stage.n && scarlet_actor::occludes(a,d,t))return 0;
    }
''' + key)
    key = "        if(q>=0){\n            Paint contact=g.tris[q].mat;"
    src = insert(src, key, '''        scarlet_actor::Hit neighbour;
        if(scarlet_actor::stage.n&&scarlet_actor::cast(origin,ambientDir,distance,neighbour)){
            vis=.07f+.93f*(1-expf(-distance*2.4f));
            bounce=scarlet_actor::material(neighbour,ambientDir).color*(.07f*vis);
        }else ''' + key.lstrip())
    key = "D V pixel(const Geo& g,const Film& f,V origin,V d,uint32_t& seed,"
    src = insert(src, key, '#include "surface.cuh"\n' + key)
    key = "    drift::Hit leaf;\n    if(drift::grove.count&&drift::cast(origin,d,t,leaf,false)){"
    src = insert(src, key, '''    scarlet_actor::Hit actorHit;
    bool actorFound=scarlet_actor::stage.n&&scarlet_actor::cast(origin,d,t,actorHit);
''' + key)
    key = "    }else if(hit<0){\n        // No fixed history correction"
    src = insert(src, key, '''    }else if(actorFound){
        movingHit=true;
        result=scarlet_actor::shade(g,f,origin,d,t,actorHit);
''' + key)
    key = "            if(ref<0)image=skyAt(rd,f,o);\n            if(ref>=0){"
    return insert(src, key, '''            scarlet_actor::Hit actorReflection;
            if(scarlet_actor::stage.n&&scarlet_actor::cast(o,rd,length,actorReflection)){
                image=scarlet_actor::shade(g,f,o,rd,length,actorReflection);
            }else if(ref<0)image=skyAt(rd,f,o);
            else{''')


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("build", type=Path)
    args = parser.parse_args()
    out = Path(os.path.abspath(args.build))
    root = Path(os.path.abspath(__file__)).parents[2]
    if (out.parent != root / 'tmp' or not re.fullmatch(r'build_r[0-9]{2,3}', out.name)
            or any(p.lstat().st_file_attributes & stat.FILE_ATTRIBUTE_REPARSE_POINT for p in (out.parent, out))):
        raise ValueError("Expected a local city build directory")
    if not (out / ".in_use").is_file() or not (out / "Astrafora.exe").is_file():
        raise ValueError("Expected an active city build")
    files = {"actor_main.cpp": host((out / "main.cpp").read_text("utf-8-sig")),
             "actor_light.cu": device((out / "light.cu").read_text("utf-8-sig"))}
    for name, text in files.items():
        if (out / name).is_symlink():
            raise ValueError("Linked staged source")
        (out / name).write_text(text, encoding="utf8")
