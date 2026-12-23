; Windows installer for the packaged game. Needs Inno Setup 6 and a Shipping build in Builds\Windows.
;   "C:\Program Files (x86)\Inno Setup 6\ISCC.exe" Tools\installer\DawnBeyondDeath.iss
; Output: Builds\DawnBeyondDeath-Setup-<version>.exe
#define AppVersion "1.0.0"
#define Build "..\..\Builds\Windows"

[Setup]
; Never change AppId: it is how an update finds the installed game.
AppId={{6E0B4C1D-3F0A-4B7E-9C55-DA3B0DEA7D01}
AppName=Dawn Beyond Death
AppVersion={#AppVersion}
AppPublisher=Joey Driedger
AppPublisherURL=https://joeydriedger.ca/projects/dawn-beyond-death
VersionInfoVersion={#AppVersion}
DefaultDirName={autopf}\Dawn Beyond Death
DisableProgramGroupPage=yes
; For this user only unless they choose otherwise, so no administrator prompt.
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0.17763
OutputDir=..\..\Builds
OutputBaseFilename=DawnBeyondDeath-Setup-{#AppVersion}
Compression=lzma2/normal
SolidCompression=no
WizardStyle=modern
UninstallDisplayIcon={app}\DawnBeyondDeath.exe

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; Flags: unchecked

[Files]
Source: "{#Build}\*"; DestDir: "{app}"; Excludes: "Manifest_*.txt,*.pdb"; Flags: recursesubdirs createallsubdirs ignoreversion

[Icons]
Name: "{autoprograms}\Dawn Beyond Death"; Filename: "{app}\DawnBeyondDeath.exe"
Name: "{autodesktop}\Dawn Beyond Death"; Filename: "{app}\DawnBeyondDeath.exe"; Tasks: desktopicon

; Saved journeys are in %LOCALAPPDATA% and are kept when the game is uninstalled.
[Run]
Filename: "{app}\DawnBeyondDeath.exe"; Description: "{cm:LaunchProgram,Dawn Beyond Death}"; Flags: nowait postinstall skipifsilent
