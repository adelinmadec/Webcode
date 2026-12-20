[Setup]
AppId={{A4A5A9E2-3E8A-4A87-9A4D-7C4E6D9B0F31}
AppName=Webcode
AppVersion=0.2.0
AppPublisher=Madec
DefaultDirName={autopf}\Webcode
DefaultGroupName=Webcode
UninstallDisplayIcon={app}\programming.ico
OutputDir=installer-output
OutputBaseFilename=Webcode-Setup-0.2.0
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
SetupIconFile=assets\icons\programming.ico
ArchitecturesInstallIn64BitMode=x64
[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
[Tasks]
Name: "desktopicon"; Description: "Create a &desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked
[Files]
Source: "staging\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
[Icons]
Name: "{group}\Webcode"; Filename: "{app}\Webcode.exe"; IconFilename: "{app}\programming.ico"
Name: "{autodesktop}\Webcode"; Filename: "{app}\Webcode.exe"; IconFilename: "{app}\programming.ico"; Tasks: desktopicon
[Run]
Filename: "{app}\Webcode.exe"; Description: "Launch Webcode"; Flags: postinstall nowait skipifsilent
