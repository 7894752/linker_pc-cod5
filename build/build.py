#!/usr/bin/env python3
r"""Build linker_pc.exe (Call of Duty: World at War Mod Tools 1.2) from src with Visual C++ 2005 (VC8 SP1).

    python -I build/build.py --out <empty folder> --vc <VC8 SP1 VC folder>
                             --sdk <Platform SDK folder> --dxsdk <DirectX SDK March 2008 folder> [--identical]

The tool folders can also come from the environment (LINKER_PC_VC, LINKER_PC_SDK, LINKER_PC_DXSDK).
Everything is described by build/linker_pc.json: all 265 compile units in fixed link order with
their flags and include paths, the link flags and libraries, the pinned SHA-256 hashes of the
tool-chain files, and the link-time stamp values of the original image.

The build writes only into --out and produces linker_pc.exe as link.exe and mt.exe write it; its
time stamps, CodeView GUID/age, and checksum differ from the original by design.  With --identical,
the build compiles libtomcrypt and db_auth.cpp through temporary leaf directory junctions under
D:\cod5\cod\modsrc (libs and src\database, creating any missing parent directories and removing
only what it created afterwards without touching any pre-existing sibling folders) so that the 55
embedded __FILE__ strings match the original, also writes linker_pc_identical.exe with the original
link-time stamps and recomputed checksum, and compares its SHA-256 with the original.

The program that is built is never run.  Needs only the Python standard library.
"""
import argparse
import hashlib
import json
import os
import struct
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
HIDDEN = 0x08000000 if os.name == 'nt' else 0
JUNCTION_TAG = 0xA0000003


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


def fail(message):
    print('ERROR: ' + message, file=sys.stderr)
    sys.exit(1)


def verify(root, files, what):
    for name, expected in files.items():
        path = root / name
        if not path.is_file():
            fail('%s: missing %s' % (what, path))
        if sha256(path) != expected:
            fail('%s: %s is not the expected version' % (what, path))


def run(command, cwd, env, log):
    done = subprocess.run([str(c) for c in command], cwd=str(cwd), env=env, stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=HIDDEN, timeout=1200)
    text = done.stdout.decode('mbcs' if os.name == 'nt' else 'utf-8', 'replace')
    log.write_text(' '.join(str(c) for c in command) + '\n' + text, encoding='utf-8')
    return done.returncode, text


def same_directory(a, b):
    return os.path.normcase(os.path.realpath(a)) == os.path.normcase(os.path.realpath(b))


class ModsrcLeafAliases:
    r"""Makes src/libs and src/src/database visible under D:\cod5\cod\modsrc for --identical builds.

    Works whether D:\cod5\cod\modsrc already exists (e.g. with sibling folders such as src\universal,
    which are never touched) or does not exist at all.  Creates only missing parent directories and
    missing leaf junctions (mklink /J, which needs no administrator rights), aborts safely if either
    leaf path already exists and points elsewhere, and removes only the junctions and empty parent
    directories created here in every case afterwards."""

    def __init__(self, spec, release_root):
        self.spec = spec
        self.release_root = Path(release_root).resolve()
        self.created = []
        self.paths = {}

    def _parents_to_create(self, leaf):
        chain = []
        cur = leaf.parent
        while cur != cur.parent:
            chain.append(cur)
            cur = cur.parent
        chain.reverse()
        return chain

    def __enter__(self):
        leaves = self.spec['leaves']
        # Pre-check drive roots and existing leaf paths before creating anything
        resolved_leaves = {}
        for key, info in leaves.items():
            leaf = Path(info['alias'])
            target = (self.release_root / info['target']).resolve()
            drive = Path(leaf.drive + '\\') if leaf.drive else None
            if drive is not None and not drive.exists():
                fail('drive %s is not available for --identical (%s).  The original image embeds '
                     '%s in __FILE__ strings; map %s or build without --identical'
                     % (drive, leaf, self.spec['base'], drive))
            if os.path.lexists(leaf) and not same_directory(leaf, target):
                fail('%s already exists and does not point to %s; move it away for --identical, '
                     'or build without --identical' % (leaf, target))
            resolved_leaves[key] = (leaf, target)

        try:
            for key, (leaf, target) in resolved_leaves.items():
                if os.path.lexists(leaf) and same_directory(leaf, target):
                    self.paths[key] = leaf
                    continue
                for parent in self._parents_to_create(leaf):
                    if not os.path.lexists(parent):
                        os.mkdir(parent)
                        self.created.append((parent, 'dir'))
                done = subprocess.run(
                    ['cmd.exe', '/d', '/c', 'mklink', '/J', str(leaf), str(target)],
                    stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN, timeout=30
                )
                if done.returncode != 0 or not same_directory(leaf, target):
                    out_text = (done.stdout + done.stderr).decode('mbcs', 'replace').strip()
                    raise OSError(out_text or ('mklink /J exited with %d' % done.returncode))
                tag = getattr(os.lstat(leaf), 'st_reparse_tag', 0)
                if tag != JUNCTION_TAG:
                    raise OSError('created path %s is not an NTFS junction (tag=%#x)' % (leaf, tag))
                self.created.append((leaf, 'junction'))
                self.paths[key] = leaf
        except OSError as exc:
            self.__exit__(type(exc), exc, None)
            fail('cannot create temporary junctions under %s for --identical (%s).  The original '
                 'image embeds those paths in __FILE__ strings; ensure %s is user-writable '
                 '(mklink /J needs no administrator rights), or build without --identical'
                 % (self.spec['base'], exc, self.spec['base']))
        return self.paths

    def __exit__(self, *exc):
        for path, kind in reversed(self.created):
            if not os.path.lexists(path):
                continue
            tag = getattr(os.lstat(path), 'st_reparse_tag', 0)
            if kind == 'junction':
                if tag == JUNCTION_TAG:
                    os.rmdir(path)  # removes only the junction itself, never its target
            elif tag == 0:
                try:
                    os.rmdir(path)  # removes only an empty directory we created
                except OSError:
                    pass


def sections(img):
    pe = struct.unpack_from('<I', img, 0x3C)[0]
    n = struct.unpack_from('<H', img, pe + 6)[0]
    first = pe + 24 + struct.unpack_from('<H', img, pe + 20)[0]
    return [struct.unpack_from('<IIII', img, first + 40 * i + 8) for i in range(n)]


def pe_checksum(data):
    """The checksum Windows computes for an image whose CheckSum field is zero."""
    total = 0
    padded = data + b'\0' * (len(data) & 1)
    for (word,) in struct.iter_unpack('<H', padded):
        total += word
        total = (total & 0xFFFF) + (total >> 16)
    total = (total & 0xFFFF) + (total >> 16)
    return (total + len(data)) & 0xFFFFFFFF


def stamp(image, values):
    """Writes the original link time stamps and CodeView GUID/age into the image's own header fields."""
    data = bytearray(image)
    pe = struct.unpack_from('<I', data, 0x3C)[0]
    data[pe + 8:pe + 12] = bytes.fromhex(values['coff_time_date_stamp'])
    secs = sections(data)

    def off(rva):
        for vsize, va, rsize, rptr in secs:
            if va <= rva < va + max(vsize, rsize):
                return rva - va + rptr
        return rva

    rva, size = struct.unpack_from('<II', data, pe + 24 + 96 + 6 * 8)
    stamps = values['debug_time_date_stamps']
    if size // 28 != len(stamps):
        fail('the image has %d debug directory entries, the original %d' % (size // 28, len(stamps)))
    for i, raw in enumerate(stamps):
        e = off(rva) + 28 * i
        data[e + 4:e + 8] = bytes.fromhex(raw)
        if struct.unpack_from('<I', data, e + 12)[0] == 2:
            p = struct.unpack_from('<I', data, e + 24)[0]
            if data[p:p + 4] != b'RSDS':
                fail('no CodeView RSDS record in the image')
            data[p + 4:p + 24] = bytes.fromhex(values['codeview_guid_age'])
    at = pe + 24 + 64
    data[at:at + 4] = b'\0\0\0\0'
    data[at:at + 4] = struct.pack('<I', pe_checksum(bytes(data)))
    return bytes(data)


def expand(text, values):
    for key, value in values.items():
        text = text.replace('{' + key + '}', value)
    return text


def main():
    env_or = lambda name, default: os.environ.get(name, default)
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', type=Path, required=True, help='output folder; must be empty or not exist')
    ap.add_argument('--vc', type=Path, default=env_or('LINKER_PC_VC', 'C:/Program Files/Microsoft Visual Studio 8/VC'),
                    help='VC folder of Visual C++ 2005 SP1 (bin, include, lib)')
    ap.add_argument('--sdk', type=Path, default=env_or('LINKER_PC_SDK', 'C:/Program Files/Microsoft Platform SDK'),
                    help='Windows Platform SDK 2003 R2 folder (Include, Lib, Bin/mt.exe)')
    ap.add_argument('--dxsdk', type=Path, default=env_or('LINKER_PC_DXSDK', 'C:/Program Files/Microsoft DirectX SDK (March 2008)'),
                    help='DirectX SDK (March 2008) folder (Include and Lib/x86/d3dx9.lib)')
    ap.add_argument('--no-verify', action='store_true', help='skip the check of the tool-chain files')
    ap.add_argument('--jobs', type=int, default=4, help='parallel compiles (default 4)')
    ap.add_argument('--identical', action='store_true',
                    help="compile libtomcrypt and db_auth.cpp via D:\\cod5\\cod\\modsrc leaf junctions, "
                         "write linker_pc_identical.exe with the original link-time stamps, and compare with the original")
    args = ap.parse_args()

    manifest = json.loads((HERE / 'linker_pc.json').read_text(encoding='utf-8'))
    vc, sdk, dxsdk = (p.resolve() for p in (args.vc, args.sdk, args.dxsdk))
    ide = vc.parent / 'Common7/IDE'
    if not args.no_verify:
        tc = manifest['toolchain']
        verify(vc, tc['vc'], 'Visual C++ 2005 SP1')
        verify(ide, tc['ide'], 'Visual C++ IDE')
        verify(sdk, tc['sdk'], 'Platform SDK')
        verify(dxsdk, tc['dxsdk'], 'DirectX SDK (March 2008)')
        verify(vc / 'include', manifest['vc_headers'], 'Visual C++ headers')

    out = args.out.resolve()
    if out.exists() and any(out.iterdir()):
        fail('%s is not empty' % out)
    obj, work = out / 'obj', out / 'work'
    for folder in (obj, work):
        folder.mkdir(parents=True, exist_ok=True)

    def environment(folder):
        e = {k: v for k, v in os.environ.items() if k.upper() not in ('INCLUDE', 'LIB', 'CL', '_CL_', 'LINK', '_LINK_')}
        e['INCLUDE'] = os.pathsep.join([str(vc / 'include'), str(sdk / 'Include'), str(dxsdk / 'Include')])
        e['LIB'] = os.pathsep.join([str(vc / 'lib'), str(sdk / 'Lib'), str(dxsdk / 'Lib/x86')])
        e['PATH'] = os.pathsep.join([str(vc / 'bin'), str(ide), e.get('PATH', '')])
        e['TMP'] = e['TEMP'] = str(folder)
        return e

    units = manifest['units']
    src_root = (ROOT / 'src').resolve()
    values = {'src': os.path.normpath(str(src_root)), 'dxsdk': os.path.normpath(str(dxsdk))}
    started = time.monotonic()

    def compile_all(aliases):
        def compile_unit(unit):
            obj_path = obj / (unit['obj'] + '.obj')
            obj_path.parent.mkdir(parents=True, exist_ok=True)
            folder = work / unit['obj']
            folder.mkdir(parents=True, exist_ok=True)
            pdb_name = 'vc80.pdb' if unit.get('kind') == 'library' else 'compiler.pdb'
            command = [vc / 'bin/cl.exe', *unit['flags']]
            command += ['/I' + expand(i, values).replace('/', '\\') for i in unit.get('include', [])]

            alias_key = unit.get('alias') if aliases else None
            if alias_key == 'database':
                # Preserve junction path verbatim (do not .resolve()) so VC8 embeds exact __FILE__
                src_arg = os.path.normpath(os.path.join(str(aliases['database']), Path(unit['source']).name))
                cwd = src_root / unit['cwd']
            elif alias_key == 'libs':
                rel_under_libs = unit['source'][len('libs/'):]
                src_arg = os.path.normpath(os.path.join(str(aliases['libs']), rel_under_libs))
                cwd = Path(os.path.normpath(os.path.join(str(aliases['libs']), unit['cwd'][len('libs/'):])))
            elif unit.get('kind') == 'library':
                src_arg = os.path.normpath(str(src_root / unit['source']))
                cwd = src_root / unit['cwd']
            else:
                src_arg = expand(unit['file'], values)
                cwd = src_root / unit['cwd']

            command += ['/Fo' + str(obj_path), '/Fd' + str(folder / pdb_name), src_arg]
            rc, text = run(command, cwd, environment(folder), folder / 'compile.log')
            return unit, rc, text

        with ThreadPoolExecutor(max(1, args.jobs)) as pool:
            results = list(pool.map(compile_unit, units))
        failed = [(u, text) for u, rc, text in results if rc]
        for u, text in failed:
            print('compile failed: %s\n%s' % (u['source'], text[-2000:]), file=sys.stderr)
        if failed:
            fail('%d of %d units did not compile' % (len(failed), len(units)))
        print('compiled %d units' % len(units), flush=True)

    if args.identical:
        with ModsrcLeafAliases(manifest['source_aliases'], ROOT) as aliases:
            compile_all(aliases)
    else:
        compile_all(None)

    link_env = environment(work)
    libraries = []
    for lib in manifest['link']['libraries']:
        members = [u for u in units if u.get('library') == lib]
        if members:
            lib_path = obj / lib
            lib_rsp = out / (Path(lib).stem + '.rsp')
            lib_rsp.write_text('\n'.join('"%s"' % (obj / (u['obj'] + '.obj')) for u in members) + '\n', encoding='ascii')
            rc, text = run([vc / 'bin/lib.exe', '/NOLOGO', '/OUT:' + str(lib_path), '@' + str(lib_rsp)],
                           out, link_env, out / ('%s.log' % lib))
            if rc:
                fail('lib failed for %s, see %s\n%s' % (lib, out / ('%s.log' % lib), text[-3000:]))
            libraries.append(str(lib_path))
        else:
            libraries.append(lib.replace('{dxsdk}', str(dxsdk)))

    image = out / 'linker_pc_unstamped.exe'
    response = list(manifest['link']['flags'])
    response += ['/OUT:' + str(image), '/PDB:' + str(out / 'linker_pc.pdb'), '/MAP:' + str(out / 'linker_pc.map')]
    response += [str(obj / (u['obj'] + '.obj')) for u in units if not u.get('library')]
    response += libraries
    rsp = out / 'link.rsp'
    rsp.write_text('\n'.join('"%s"' % r if ' ' in r else r for r in response) + '\n', encoding='ascii')
    print('linking %d direct objects and %d archive members' % (
        sum(1 for u in units if not u.get('library')),
        sum(1 for u in units if u.get('library')),
    ), flush=True)
    rc, text = run([vc / 'bin/link.exe', '@' + str(rsp)], out, link_env, out / 'link.log')
    if rc:
        fail('link failed, see %s\n%s' % (out / 'link.log', text[-3000:]))
    rc, text = run([sdk / 'Bin/mt.exe', '-nologo', '-manifest', ROOT / manifest['link']['manifest'],
                    '-outputresource:%s;1' % image], out, link_env, out / 'manifest.log')
    if rc:
        fail('mt failed, see %s\n%s' % (out / 'manifest.log', text[-3000:]))

    final = out / 'linker_pc.exe'
    final.write_bytes(image.read_bytes())
    print('%s  %s  (%.0f s)' % (sha256(final), final, time.monotonic() - started))
    if not args.identical:
        print('built; run with --identical to build via %s leaf junctions with the original link-time stamps and compare with the original'
              % manifest['source_aliases']['base'])
        return 0
    stamped = out / 'linker_pc_identical.exe'
    stamped.write_bytes(stamp(image.read_bytes(), manifest['stamp']))
    digest = sha256(stamped)
    print('%s  %s' % (digest, stamped))
    if digest == manifest['original_sha256']:
        print('IDENTICAL to the original image')
        return 0
    print('DIFFERENT from the original image (expected %s)' % manifest['original_sha256'])
    return 1


if __name__ == '__main__':
    sys.exit(main())
