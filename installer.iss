[Setup]
AppId={{A4A5A9E2-3E8A-4A87-9A4D-7C4E6D9B0F31}
AppName=Webcode
AppVersion=0.1.0
AppPublisher=Madec
DefaultDirName={autopf}\Webcode
DefaultGroupName=Webcode
UninstallDisplayIcon={app}\Webcode.exe
OutputDir=installer-output
OutputBaseFilename=Webcode-Setup-0.1.0
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
ArchitecturesInstallIn64BitMode=x64
SetupIconFile=

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a &desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked

[Files]
Source: "staging\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Webcode"; Filename: "{app}\Webcode.exe"
Name: "{autodesktop}\Webcode"; Filename: "{app}\Webcode.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\Webcode.exe"; Description: "Launch Webcode"; Flags: postinstall nowait skipifsilent
