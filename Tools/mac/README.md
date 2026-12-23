# Building the Mac version

Written on Windows; **not run on a Mac yet**. Do the first build by hand (steps 1 to 3), play it, and only then set up the pipeline.

## 1. What the Mac needs

- Apple Silicon. M2 or later is the safer choice: Epic lists Virtual Shadow Maps, which the game uses, as beta on M2 and later.
- macOS 14.5 or later (Epic recommends the latest macOS 15).
- Xcode 26.1.1, the version Unreal 5.8 is made for. Epic says 26.4 does not work, and there are reports of crashes with 26.5.
- Plenty of free disk space for Unreal, Xcode and the build. The script stops if less than 40 GB is left after those are installed.

Check the Mac with:

    sw_vers; sysctl -n machdep.cpu.brand_string; df -h /; xcodebuild -version

## 2. Install

1. Xcode 26.1.1 from https://developer.apple.com/download/all/ . Open it once, then:

       sudo xcode-select -s /Applications/Xcode.app
       sudo xcodebuild -license accept
       xcodebuild -downloadComponent MetalToolchain

2. Unreal Engine 5.8 from the Epic Games Launcher.
3. Git LFS (`brew install git-lfs`), then the game:

       git lfs install
       git clone https://github.com/JosephDriedger/DawnBeyondDeath.git

## 3. Build

    cd DawnBeyondDeath
    Tools/mac/build_mac.sh

If Unreal is somewhere else, put `UE_ROOT="/path/to/UE_5.8"` in front. The first build compiles all the shaders and is slow.
It leaves `Builds/Mac/app/Dawn Beyond Death.app` and `Builds/Mac/dmg/DawnBeyondDeath-1.0.0.dmg`. Play it through before it goes online.

To upload: install butler (https://itch.io/docs/butler/), run `butler login`, then `Tools/mac/build_mac.sh --push`.
This builds again and fills the itch.io channels `mac` and `mac-installer`.

## 4. Pipeline (after a build has worked by hand)

1. Make a **private** GitHub repository, for example `DawnBeyondDeath-Builds`, and copy `build-mac.yml` to `.github/workflows/` in it.
2. In that repository: Settings > Actions > Runners > New self-hosted runner > macOS, ARM64. Run the commands it shows on the Mac.
   Start the runner with `./run.sh` while logged in to the Mac, and leave it running during a build.
3. Start a build from the Actions tab, or with:

       gh workflow run build-mac.yml -R JosephDriedger/DawnBeyondDeath-Builds -f version=1.0.0 -f push=false

## Signing

The app is signed only to run locally. Players who download it get a warning and must allow it in
System Settings > Privacy & Security > Open Anyway. Removing the warning needs a paid Apple Developer account (Developer ID signing
and notarisation), which this script does not do.
