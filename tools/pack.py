"""Pack the app and the overlay as .ipk files: python3 tools/pack.py <built app> <out folder>"""
import io
import json
import os
import sys
import tarfile
import time

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
NOW = int(time.time()) - 60   # the TV's installer refuses files dated 1970


def tar(files):
    out = io.BytesIO()
    with tarfile.open(fileobj=out, mode='w:gz', format=tarfile.GNU_FORMAT) as t:
        folders = set()
        for name, data, mode in files:
            parts = name.split('/')[:-1]
            for i in range(1, len(parts) + 1):
                d = '/'.join(parts[:i])
                if d in folders: continue
                folders.add(d); e = tarfile.TarInfo('./' + d); e.type = tarfile.DIRTYPE; e.mode = 0o755; e.mtime = NOW; t.addfile(e)
            e = tarfile.TarInfo('./' + name); e.size = len(data); e.mode = mode; e.mtime = NOW; t.addfile(e, io.BytesIO(data))
    return out.getvalue()


def tree(folder, at=''):
    for base, _, names in sorted(os.walk(os.path.join(ROOT, folder))):
        for n in sorted(names):
            if n.startswith('.'): continue
            p = os.path.join(base, n); yield os.path.join(at, os.path.relpath(p, os.path.join(ROOT, folder))), open(p, 'rb').read(), 0o644


def ipk(out, files):
    files = list(files)
    info = json.loads(next(d for n, d, _ in files if n == 'appinfo.json')); app = info['id']; at = 'usr/palm/applications/' + app + '/'
    pkg = 'usr/palm/packages/' + app + '/packageinfo.json'
    data = tar([(at + n, d, m) for n, d, m in files] + [(pkg, json.dumps({'id': app, 'version': info['version'], 'app': app, 'vendor': info['vendor'], 'loc_name': info['title']}).encode(), 0o644)])
    control = 'Package: %s\nVersion: %s\nSection: misc\nPriority: optional\nArchitecture: all\nInstalled-Size: %d\nMaintainer: Carina <nobody@example.com>\nDescription: %s\nwebOS-Package-Format-Version: 2\nwebOS-Packager-Version: x.y.x\n' % (app, info['version'], len(data), info['title'])
    with open(os.path.join(out, app + '.ipk'), 'wb') as f:
        f.write(b'!<arch>\n')
        for name, d in (('debian-binary', b'2.0\n'), ('control.tar.gz', tar([('control', control.encode(), 0o644)])), ('data.tar.gz', data)):
            f.write(('%-16s%-12d%-6d%-6d%-8s%-10d`\n' % (name, 0, 0, 0, '100644', len(d))).encode() + d + (b'\n' if len(d) & 1 else b''))
    print(app, info['version'], len(data) // 1024, 'KB')


def main(built, out):
    ipk(out, [('carina', open(built, 'rb').read(), 0o755)] + list(tree('app/files')) + list(tree('service', 'service')) + list(tree('saver', 'saver')))
    fonts = [(n, d, m) for n, d, m in tree('app/files') if n == 'icon.png' or n.startswith('icon/') or n in ('Outfit-Regular.ttf', 'Manrope-Regular.ttf', 'Manrope-SemiBold.ttf')]
    ipk(out, list(tree('overlay')) + fonts)


main(*sys.argv[1:3])
