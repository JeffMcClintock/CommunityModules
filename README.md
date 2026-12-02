# modules
SynthEdit modules
Please create a directory for your own modules. Don't mess with other peoples modules.

To create a Visual Studio Project use CMake GUI. Set the source code location to the 'CommunityModules' folder. Set where to build the binaries as a folder outside the CommunityModules folder e.g. 'C:\SE\build_CM'. HIt 'Configure', then 'Generate', 'Open Project'

You can set the 'Post Build Event' as: copy "$(OutDir)$(TargetName)$(TargetExt)" "C:\Program Files\Common Files\SynthEdit\modules-staged\"
to automatically copy your module to the staging folder for hot-reload.

## Linux

### Installing the modules

You need SynthEdit for Linux (64-bit x86, glibc 2.39 or newer, e.g. Ubuntu 24.04+).

1. Download https://synthedit.com/modules/community_modules-linux-x64.tar.gz
2. Extract it into SynthEdit's third-party modules folder:

       mkdir -p ~/.local/share/SynthEdit/modules
       tar -xzf community_modules-linux-x64.tar.gz -C ~/.local/share/SynthEdit/modules

3. Restart SynthEdit. The modules appear in the module browser.

The archive unpacks to a single `Community` folder. To update, extract a newer archive over it. To uninstall, delete `~/.local/share/SynthEdit/modules/Community`.

### Building the modules

Build with GCC 13 or newer:

    cmake -S . -B ../build_CM -G Ninja -DCMAKE_BUILD_TYPE=Release
    cmake --build ../build_CM

Each module is built as `Name.sem` (or `Name.gmpi`) with its `Name.sem.xml` beside it. Copy both to `~/.local/share/SynthEdit/modules` and restart SynthEdit to try your module.