# Copyright © 2026 Khrustal & Mann
#              MELBOURNE, VICTORIA, AUSTRALIA, 3000
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
# implied. See the License for the specific language governing
# permissions and limitations under the License.
#
#  msgcore_update.py -- move the packages to a new Msgcore release.
#
#      python3 .github/ci/msgcore_update.py 5.0.2
#
#  Writes tools/nuget/msgcore-version.txt. When the version in
#  Targetcore_version.h is already tagged it also starts the next patch version,
#  everywhere that version is written, because a published package can't be
#  replaced. Prints a title for the commit. Run by msgcore-update.yml.

import re
import subprocess
import sys


def read(path):
    with open(path, encoding='utf-8', newline='') as f:
        return f.read()


def write(path, text):
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write(text)


def edit(path, changes):
    """Replace the only match of each pattern, or stop before writing."""
    text = read(path)
    for pattern, new in changes:
        text, count = re.subn(pattern, lambda m: new, text, flags=re.M)
        if count != 1:
            sys.exit(f'{path}: expected one match of {pattern}, found {count}')
    write(path, text)


def key(version):
    return tuple(int(n) for n in version.split('.'))


def main():
    if len(sys.argv) != 2 or not re.fullmatch(r'\d+\.\d+\.\d+', sys.argv[1]):
        sys.exit('usage: msgcore_update.py X.Y.Z')
    msgcore = sys.argv[1]
    pin = 'tools/nuget/msgcore-version.txt'
    if key(msgcore) <= key(read(pin).strip()):
        sys.exit(f'{pin} already says {read(pin).strip()}')

    header = read('Targetcore_version.h')
    old = re.search(r'^#define TARGETCORE_VERSION_STRING "(\d+\.\d+\.\d+)\.0"', header, re.M).group(1)
    tagged = subprocess.run(['git', 'tag', '-l', f'v{old}'], check=True,
                            capture_output=True, text=True).stdout.strip()
    if not tagged:
        write(pin, msgcore + '\n')
        print(f'The packages come with Msgcore {msgcore}')
        return

    major, minor, patch = key(old)
    patch += 1
    new = f'{major}.{minor}.{patch}'
    edit('Targetcore_version.h', [
        (rf'^//  {re.escape(old)}\.0, a ',
         f'//  {new}.0, a PATCH on {old}: the packages come with Msgcore {msgcore}.\n//\n'
         f'//  BELOW IS THE {old} RATIONALE.\n//\n//  {old}.0, a '),
        (r'^#define TARGETCORE_VERSION_PATCH  \d+', f'#define TARGETCORE_VERSION_PATCH  {patch}'),
        (r'^#define TARGETCORE_VERSION_COMMAS .*$',
         f'#define TARGETCORE_VERSION_COMMAS {major},{minor},{patch},0'),
        (r'^#define TARGETCORE_VERSION_STRING .*$', f'#define TARGETCORE_VERSION_STRING "{new}.0"'),
        (r'^//  0x[0-9A-Fa-f]{8} is [\d.]+;', f'//  0x{major:02X}{minor:02X}{patch:02X}00 is {new}.0;'),
        (r'^#define TARGETCORE_VERSION_HEX .*$',
         f'#define TARGETCORE_VERSION_HEX    0x{major:02X}{minor:02X}{patch:02X}00'),
    ])
    edit('vcpkg.json', [(rf'"version-string": "{re.escape(old)}"', f'"version-string": "{new}"')])
    edit('Readme.md', [(rf'The current release is \*\*{re.escape(old)}\*\* \(tag `v{re.escape(old)}`\)',
                        f'The current release is **{new}** (tag `v{new}`)')])
    edit('RELEASE_NOTES.md', [(rf'^## {re.escape(old)}$',
                               f'## {new}\n\nA patch release: the NuGet package comes with Msgcore '
                               f'{msgcore}.\n\n## {old}')])
    write(pin, msgcore + '\n')
    print(f'Targetcore is {new}: the packages come with Msgcore {msgcore}')


if __name__ == '__main__':
    main()
