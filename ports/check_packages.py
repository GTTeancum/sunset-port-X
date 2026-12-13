"""
    Name:        check_packages.py
    Description: the release's nine packages checked before a player gets them: together, as the release has them, and
                 a computer's one by one, unpacked and started on its own system as a launcher does. The CI runs it
                 (.github/workflows/build.yml): with a problem there is no release
    Version:     0.1.0
    Created:     12-12-2026
    Modified:    12-12-2026
    Author:      Sebastian Toyos

    license:BSD-3-Clause
    Why (a Mac player's report on RecompLauncher, 12-12-2026, "missing setup file"): its shop reads a release and takes
    each computer's package by the file's name, and of 1.0.4's it took the Anbernic's for Windows (a .zip that names no
    system is Windows') and the arcade's for the Mac (the first of two "universal" ones). Its launcher then looks in
    the package for the program that recomplauncher.json starts, which was in neither.

    Of the nine it looks at: each one there and no other; the shop's rule (file_system, shop_pick: the ones of its
    page's submit form, assets/site.js) taking the right one for each computer; the program each recomplauncher.json
    starts in its package, with the permission to run; the glibc and the macOS its programs need, the ones it says
    (RecompLauncher tells a player whose system is older); the devices' tools; and nothing of the game's data.

    python3 ports/check_packages.py DIST            the nine packages in the folder DIST
    python3 ports/check_packages.py --run PACKAGE   one, unpacked and run on this system as the launcher does: with
                                                    --prepare and no ROM set, with --prepare and a wrong one, and
                                                    started (with no set it asks for it, and stays)
"""
import argparse
import json
import os
import plistlib
import re
import subprocess
import sys
import tarfile
import tempfile
import zipfile
from concurrent.futures import ThreadPoolExecutor

# the release's nine packages
PACKAGES = [
    "ssriders-windows-x64.zip",
    "ssriders-linux-x64.tar.gz",
    "ssriders-raspberrypi-arm64.tar.gz",
    "ssriders-macos-universal.zip",
    "ssriders-arcade-macos.zip",
    "ssriders-switch-arm64.zip",
    "ssriders-android-arm64-armv7.zip",
    "ssriders-anbernic-arm64.zip",
    "ssriders-ios-arm64.zip",
]

# the five computer packages: their system and the one folder they hold
COMPUTERS = {
    "ssriders-windows-x64.zip": ("windows", "ssriders"),
    "ssriders-linux-x64.tar.gz": ("linux", "ssriders"),
    "ssriders-raspberrypi-arm64.tar.gz": ("linux", "ssriders"),
    "ssriders-macos-universal.zip": ("macos", "ssriders"),
    "ssriders-arcade-macos.zip": ("macos", "ssriders-arcade"),
}

# the devices' packages: the tool that makes the player's games, beside them for the three computers (iOS has none)
DEVICES = {
    "ssriders-switch-arm64.zip": "Sunset Riders NSP",
    "ssriders-android-arm64-armv7.zip": "Sunset Riders APK",
    "ssriders-anbernic-arm64.zip": "Sunset Riders Anbernic",
    "ssriders-ios-arm64.zip": "",
}

# the endings of the game's files that must not be in a package
GAME_ENDINGS = (".assets", "-debug.apk", "/ssriders.zip", "/ssriders.7z", ".nv")


def keep(name):
    """The name to keep, or None when it is a macOS resource fork."""
    if name.startswith("__MACOSX/") or os.path.basename(name).startswith("._"):
        return None
    return name.replace("\\", "/")


def read_package(path):
    """Read a package into {name: (mode, data)}, without folders."""
    files = {}
    if path.endswith(".zip"):
        with zipfile.ZipFile(path) as archive:
            for info in archive.infolist():
                if info.is_dir():
                    continue
                name = keep(info.filename)
                if name is None:
                    continue
                files[name] = (info.external_attr >> 16, archive.read(info))
        return files
    with tarfile.open(path, "r:gz") as archive:
        for member in archive.getmembers():
            if not member.isfile():
                continue
            name = keep(member.name)
            if name is None:
                continue
            handle = archive.extractfile(member)
            files[name] = (member.mode, handle.read() if handle else b"")
    return files


def read_all(dist, names):
    """Read the packages of a folder with a thread each, in the order of the list."""
    out = {}
    if not names:
        return out
    with ThreadPoolExecutor(max_workers=len(names)) as pool:
        futures = {name: pool.submit(read_package, os.path.join(dist, name)) for name in names}
        for name in names:
            try:
                out[name] = futures[name].result()
            except Exception as error:  # a package that cannot be opened is a line, not a traceback
                out[name] = error
    return out


def file_system(name):
    """The system the shop's rule gives a file name."""
    low = name.lower()
    if low.endswith(".apk"):
        return "android"
    mac = re.search(r"(^|[^a-z])(mac|macos|macosx|osx|darwin|apple)([^a-z]|$)|\.dmg$|\.app\.(zip|tar\.gz)$", low)
    linux = re.search(r"linux|appimage|ubuntu|debian|steam-?deck|flatpak", low)
    win = re.search(r"windows|win64|win32|(^|[-_. ])win([-_. ]|$)", low)
    if win and not linux and not mac:
        return "windows"
    if linux:
        return "linux"
    if mac:
        return "macos"
    if win:
        return "windows"
    return "linux" if low.endswith(".tar.gz") else "windows"


def shop_pick(names, system):
    """The name the shop picks for a system among the ones it lists."""
    best = None
    points_best = None
    for name in sorted(names):
        if file_system(name) != system:
            continue
        low = name.lower()
        points = 0
        if system == "macos" and re.search(r"arm64|universal|apple", low):
            points += 2
        if system != "macos" and re.search(r"arm64|aarch64|armv7|armhf", low):
            points -= 3
        if re.search(r"x86(?!_64)|win32|i386|i686|32-?bit", low):
            points -= 2
        if re.search(r"setup|installer", low):
            points -= 1
        if points_best is None or points > points_best:
            best = name
            points_best = points
    return best


def package_names(dist):
    """The names in a folder that could be packages of the release."""
    out = []
    for name in sorted(os.listdir(dist)):
        if not name.startswith("ssriders-") or name.endswith("-kit.tar.gz"):
            continue
        if name.endswith(".zip") or name.endswith(".tar.gz"):
            out.append(name)
    return out


def check_picks(names):
    """The lines for what the shop would pick among the names of the folder."""
    lines = []
    wanted = (("windows", "ssriders-windows-x64.zip"), ("linux", "ssriders-linux-x64.tar.gz"),
              ("macos", "ssriders-macos-universal.zip"))
    for system, right in wanted:
        if right not in names:
            continue
        picked = shop_pick(names, system)
        if picked is not None and picked != right:
            lines.append("WRONG %s: RecompLauncher's shop would take it for %s, not %s" % (picked, system, right))
    return lines


def top_folder(files):
    """The one folder at the top of a package, or None."""
    tops = {name.split("/")[0] for name in files}
    if len(tops) != 1:
        return None
    top = next(iter(tops))
    return top if any(name.startswith(top + "/") for name in files) else None


def in_folder(files, base, name):
    """True when a file or a folder of that name is in the package's folder."""
    if base + name in files:
        return True
    return any(key.startswith(base + name + "/") for key in files)


def read_config(files, base):
    """recomplauncher.json of a package, or None when it is not there or is not JSON."""
    key = base + "recomplauncher.json"
    if key not in files:
        return None
    try:
        config = json.loads(files[key][1].decode("utf-8"))
    except (ValueError, UnicodeDecodeError, AttributeError):
        return None
    return config if isinstance(config, dict) else None


def program_list(entry):
    """The list of programs recomplauncher.json's start or prepare names."""
    if not isinstance(entry, dict):
        return []
    program = entry.get("program")
    if isinstance(program, str):
        return [program]
    if isinstance(program, list):
        return [item for item in program if isinstance(item, str)]
    return []


def wanted_name(program, system):
    """The name this system would use among the ones recomplauncher.json lists."""
    end = {"windows": ".exe", "macos": ".app", "linux": ""}[system]
    for item in program:
        if item.endswith(end) if end else not item.endswith((".exe", ".app")):
            return item
    return program[0] if program else ""


def app_plist(files, base, name):
    """A .app's Info.plist, or {} when it is not there or cannot be read."""
    key = base + name + "/Contents/Info.plist"
    if key not in files:
        return {}
    try:
        return plistlib.loads(files[key][1])
    except Exception:    # (plistlib: ValueError, ExpatError, InvalidFileException...)
        return {}


def app_executable(files, base, name):
    """The path of the program inside a .app, or None when its Info.plist names none."""
    executable = app_plist(files, base, name).get("CFBundleExecutable")
    return base + name + "/Contents/MacOS/" + str(executable) if executable else None


def find_program(files, base, config, system, key):
    """The path of the program recomplauncher.json names, as this system runs it."""
    for item in program_list(config.get(key)):
        if not in_folder(files, base, item):
            continue
        if system == "macos" and item.endswith(".app"):
            return app_executable(files, base, item)
        return base + item
    return None


def version_tuple(value):
    """A version as a tuple of ints, to compare "11" with "11.0"."""
    return tuple(int(part) for part in re.findall(r"\d+", str(value)))


def same_version(have, wanted):
    """True when two versions are the same, "11" and "11.0" being so."""
    if wanted is None:
        return False
    left = version_tuple(have)
    right = version_tuple(wanted)
    size = max(len(left), len(right))
    left = left + (0,) * (size - len(left))
    right = right + (0,) * (size - len(right))
    return left == right


def system_version(config, system, key):
    """One value of system.<system>.<key> of recomplauncher.json."""
    entry = config.get("system")
    if not isinstance(entry, dict):
        return None
    entry = entry.get(system)
    if not isinstance(entry, dict):
        return None
    value = entry.get(key)
    return value if isinstance(value, str) else None


def newest_glibc(files):
    """The newest glibc version the package's ELF programs need, as (tuple, text)."""
    best = None
    for mode, data in files.values():
        if not data.startswith(b"\x7fELF"):
            continue
        for match in re.findall(rb"GLIBC_(\d+\.\d+(?:\.\d+)?)\0", data):
            version = match.decode("ascii")
            found = version_tuple(version)
            if best is None or found > best[0]:
                best = (found, version)
    return best


def check_executable(files, base, item, system, problems):
    """The program of a package must be there and executable on this system."""
    if system == "macos" and item.endswith(".app"):
        path = app_executable(files, base, item)
    else:
        path = base + item
    if path not in files:
        problems.append("%s has no program" % item)
    elif system != "windows" and files[path][0] & 0o111 == 0:
        problems.append("%s is not executable" % path)


def check_programs(files, base, config, system, problems):
    """The programs recomplauncher.json names must be in the package and executable."""
    seen = set()
    for key in ("start", "prepare"):
        program = program_list(config.get(key))
        found = None
        for item in program:
            if in_folder(files, base, item):
                found = item
                break
        if found is not None:
            if found not in seen:
                seen.add(found)
                check_executable(files, base, found, system, problems)
            continue
        item = wanted_name(program, system) or "no program"
        if item not in seen:
            seen.add(item)
            problems.append("recomplauncher.json starts %s, which is not in it" % item)


def check_glibc(files, config, problems):
    """The glibc the package's programs need must be the one recomplauncher.json says."""
    newest = newest_glibc(files)
    if newest is None:
        return
    wanted = system_version(config, "linux", "glibc")
    if wanted is None or newest[0] > version_tuple(wanted):
        problems.append("its programs need glibc %s, recomplauncher.json says %s"
                        % (newest[1], wanted or "none"))


def check_macos_version(files, base, config, problems):
    """The oldest macOS the .app says must be the one recomplauncher.json says."""
    wanted = system_version(config, "macos", "version")
    for item in program_list(config.get("start")):
        plist = app_plist(files, base, item)
        have = plist.get("LSMinimumSystemVersion")
        if plist and (have is None or not same_version(have, wanted)):
            problems.append("%s says LSMinimumSystemVersion %s, recomplauncher.json macOS %s"
                            % (item, have or "none", wanted or "none"))


def check_computer(name, files, problems):
    """Check one of the five computer packages."""
    system, top = COMPUTERS[name]
    folder = top_folder(files)
    if folder is None:
        problems.append("it has not one folder at its top")
        return
    if folder != top:
        problems.append("its top folder is %s, not %s" % (folder, top))
        return
    base = top + "/"
    for wanted in ("README.txt", "LICENSE.txt", "font.bmp", "recomplauncher.json"):
        if wanted == "font.bmp" and system == "macos":
            continue
        if base + wanted not in files:
            problems.append("%s is missing" % wanted)
    config = read_config(files, base)
    if config is None:
        if base + "recomplauncher.json" in files:
            problems.append("recomplauncher.json is not JSON")
        return
    check_programs(files, base, config, system, problems)
    if system == "linux":
        check_glibc(files, config, problems)
    if system == "macos":
        check_macos_version(files, base, config, problems)


def check_device(name, files, problems):
    """Check one of the four device packages."""
    tool = DEVICES[name]
    folder = top_folder(files)
    if folder is None:
        problems.append("it has not one folder at its top")
        return
    base = folder + "/"
    for wanted in ("README.txt", "LICENSE.txt"):
        if base + wanted not in files:
            problems.append("%s is missing" % wanted)
    if tool:
        for suffix in (".exe", " (macOS)", " (Linux)"):
            item = tool + suffix
            if base + item not in files:
                problems.append("%s is missing" % item)
            elif suffix != ".exe" and files[base + item][0] & 0o111 == 0:
                problems.append("%s is not executable" % item)
        return
    for item in ("ios/Sunset Riders Most Wanted Edition.ipa", "ios/Sunset Riders Arcade.ipa"):
        if base + item not in files:
            problems.append("%s is missing" % item)


def check_game_files(files, problems):
    """No file of the game may be in a package."""
    for name in sorted(files):
        for ending in GAME_ENDINGS:
            if name.endswith(ending):
                problems.append("carries %s" % name)
                break


def check_dist(dist):
    """Check the nine packages of a folder, one line per problem."""
    names = package_names(dist)
    lines = []
    for name in PACKAGES:
        if name not in names:
            lines.append("WRONG %s: missing" % name)
    loaded = read_all(dist, [name for name in PACKAGES if name in names])
    for name in PACKAGES:
        if name not in names:
            continue
        result = loaded[name]
        if isinstance(result, BaseException):
            lines.append("WRONG %s: cannot be opened: %s" % (name, result))
            continue
        found = []
        if name in COMPUTERS:
            check_computer(name, result, found)
        else:
            check_device(name, result, found)
        check_game_files(result, found)
        if found:
            lines.extend("WRONG %s: %s" % (name, text) for text in found)
        else:
            lines.append("ok    %s" % name)
    lines.extend(check_picks(names))
    for name in sorted(set(names) - set(PACKAGES)):
        lines.append("WRONG %s: not one of the release's packages" % name)
    for line in lines:
        print(line)
    return 1 if any(line.startswith("WRONG") for line in lines) else 0


def safe_path(folder, name):
    """The path of a file inside a folder, or None when it ends outside."""
    target = os.path.realpath(os.path.join(folder, name))
    base = os.path.realpath(folder)
    if target == base or not target.startswith(base + os.sep):
        return None
    return target


def player_env(data):
    """The environment the launcher gives the program."""
    env = dict(os.environ)
    env.update({
        "RECOMPLAUNCHER": "1",
        "RECOMPLAUNCHER_DATA": data,
        "SDL_VIDEO_DRIVER": "dummy",
        "SDL_AUDIO_DRIVER": "dummy",
        "SDL_VIDEODRIVER": "dummy",
        "SDL_AUDIODRIVER": "dummy",
    })
    return env


def run_program(program, arguments, folder, env):
    """A program run to its end: (its code, its output), the code None when it does not start or end."""
    try:
        done = subprocess.run([program] + arguments, cwd=folder, env=env, timeout=60,
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    except subprocess.TimeoutExpired:
        return None, "it does not end in 60 seconds"
    except OSError as error:
        return None, str(error)
    return done.returncode, done.stdout.decode("utf-8", "replace")


def make_game(root):
    """A .zip that is not the ROM set, as a player can pick."""
    path = os.path.join(root, "other.zip")
    with zipfile.ZipFile(path, "w") as archive:
        archive.writestr("notes.txt", "Sunset Riders\n")
    return path


def run_steps(files, base, config, system, unpacked, data):
    """The launcher's steps with an unpacked package: prepare with no set, prepare with a wrong one, start."""
    programs = {}
    for key in ("prepare", "start"):
        path = find_program(files, base, config, system, key)
        if path not in files:
            return ["recomplauncher.json starts %s, which is not in it"
                    % (wanted_name(program_list(config.get(key)), system) or "no program")]
        programs[key] = os.path.join(unpacked, *path.split("/"))
    folder = os.path.join(unpacked, base.rstrip("/"))
    env = player_env(data)
    problems = []
    for arguments, right, says in ((["--prepare"], 3, "progress"),
                                   (["--prepare", "--game=" + make_game(data)], 2, "wrong-input game")):
        code, output = run_program(programs["prepare"], arguments, folder, env)
        if code != right or says not in output:
            problems.append("%s ends with %s, not %d: %s"
                            % (" ".join(arguments), "no code" if code is None else code, right, output[-300:]))
    with tempfile.TemporaryFile() as log:
        try:
            process = subprocess.Popen([programs["start"]], cwd=folder, env=env, stdin=subprocess.DEVNULL, stdout=log,
                                       stderr=subprocess.STDOUT)
        except OSError as error:
            return problems + ["it does not start: %s" % error]
        try:
            code = process.wait(timeout=5)
            log.seek(0)
            problems.append("started, it ends by itself with %s: %s"
                            % (code, log.read().decode("utf-8", "replace")[-300:]))
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()
    return problems


def run_package(path):
    """One package unpacked in a new folder and run on this system as the launcher does."""
    name = os.path.basename(path)
    system = {"win32": "windows", "darwin": "macos"}.get(sys.platform, "linux")
    problems = []
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as root:
        unpacked = os.path.join(root, "a player")
        data = os.path.join(root, "data")
        os.mkdir(unpacked)
        os.mkdir(data)
        try:
            files = read_package(path)
            for key, (mode, content) in files.items():
                target = safe_path(unpacked, key)
                if target is None:
                    raise ValueError("%s would end outside the folder" % key)
                os.makedirs(os.path.dirname(target), exist_ok=True)
                with open(target, "wb") as handle:
                    handle.write(content)
                if mode:
                    os.chmod(target, mode & 0o777)
        except Exception as error:    # (a package that cannot be opened is a line, not a traceback)
            print("WRONG %s: cannot be unpacked: %s" % (name, error))
            return 1
        base = (top_folder(files) or "") + "/"
        config = read_config(files, base)
        if config is None:
            problems.append("it has no recomplauncher.json that can be read")
        else:
            problems = run_steps(files, base, config, system, unpacked, data)
    for text in problems:
        print("WRONG %s: %s" % (name, text))
    if not problems:
        print("ok    %s: prepares and starts as the launcher does" % name)
    return 1 if problems else 0


def main():
    parser = argparse.ArgumentParser(description="The release's packages, as a player gets them")
    parser.add_argument("--run", action="store_true", help="PATH is one package: unpack it and run it on this system")
    parser.add_argument("path", metavar="PATH", help="the folder with the nine packages, or with --run one package")
    arguments = parser.parse_args()
    if not os.path.exists(arguments.path):
        sys.exit("check_packages: missing " + arguments.path)
    return run_package(arguments.path) if arguments.run else check_dist(arguments.path)


if __name__ == "__main__":
    sys.exit(main())
