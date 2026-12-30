"""Build the app for the TV with clang and lld alone.

The TV's own libraries are linked by name against empty stand-ins made here, so
it needs no SDK or sysroot: python3 tools/build.py <clang> <ld.lld> <out>
"""
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TARGET = ['--target=armv7-linux-gnueabi', '-mfloat-abi=softfp', '-mfpu=neon', '-mcpu=cortex-a53']
START = '''.syntax unified
.globl _start
_start: mov fp,#0
 mov lr,#0
 pop {r1}
 mov r2,sp
 push {r2}
 push {r0}
 mov r3,#0
 push {r3}
 ldr r0,=main
 bl __libc_start_main
 bl abort
'''


def library(symbol):
    if symbol.startswith('SDL_'): return 'libSDL2-2.0.so.0'
    if symbol.startswith('IMG_'): return 'libSDL2_image-2.0.so.0'
    if symbol.startswith('TTF_'): return 'libSDL2_ttf-2.0.so.0'
    if symbol.startswith('gl'): return 'libGLESv2.so.2'
    if symbol.startswith('__aeabi'): return 'libgcc_s.so.1'
    if symbol in ('expf', 'sinf', 'cosf', 'sqrtf', 'sin', 'fmod'): return 'libm.so.6'
    return 'libc.so.6'


def build(clang, lld, out):
    with tempfile.TemporaryDirectory() as tmp:
        def run(*args): subprocess.run(args, check=True)
        at = lambda name: os.path.join(tmp, name)
        run(clang, *TARGET, '-std=gnu99', '-O2', '-Wall', '-Wextra', '-Werror', '-Wno-incompatible-library-redeclaration', '-fno-stack-protector',
            '-c', os.path.join(HERE, '..', 'app', 'home.c'), '-o', at('home.o'))
        with open(at('start.s'), 'w') as f: f.write(START)
        run(clang, *TARGET, '-c', at('start.s'), '-o', at('start.o'))
        probe = subprocess.run([lld, '-o', at('x'), at('start.o'), at('home.o'), '--error-limit=0'], capture_output=True, text=True).stderr
        libs = {}
        for symbol in sorted(set(re.findall(r'undefined symbol: (\S+)', probe))): libs.setdefault(library(symbol), []).append(symbol)
        stubs = []
        for name, symbols in libs.items():
            with open(at(name + '.s'), 'w') as f:
                for s in symbols: f.write('.globl %s\n.type %s,%%function\n%s: bx lr\n' % (s, s, s))
            run(clang, *TARGET, '-c', at(name + '.s'), '-o', at(name + '.o'))
            run(lld, '-shared', '-soname', name, '-o', at(name), at(name + '.o'))
            stubs.append(at(name))
        run(lld, '-o', out, at('start.o'), at('home.o'), *stubs, '--dynamic-linker', '/lib/ld-linux.so.3', '-z', 'noexecstack', '--gc-sections', '-s')
    os.chmod(out, 0o755)


if __name__ == '__main__':
    build(*sys.argv[1:4])
