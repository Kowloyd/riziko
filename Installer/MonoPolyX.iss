; Inno Setup 6. ISCC /DBuildDir=<...\MonoPolyX_artefacts\Release> /DOutDir=<...> Installer\MonoPolyX.iss
#define AppName "MONO-POLY X"
#define AppVer "1.0.0"
[Setup]
AppId={{7C0B7F0E-5B0C-4E55-9E43-3D1B6A6C81F2}
AppName={#AppName}
AppVersion={#AppVer}
AppPublisher=MonoPolyX
DefaultDirName={autopf}\{#AppName}
DisableProgramGroupPage=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
Compression=lzma2
SolidCompression=yes
OutputDir={#OutDir}
OutputBaseFilename=MonoPolyX-{#AppVer}-Windows-x64-Setup
UninstallDisplayName={#AppName}
[Types]
Name: "full"; Description: "VST3 + Standalone"
Name: "custom"; Description: "Custom"; Flags: iscustom
[Components]
Name: "vst3"; Description: "VST3 plug-in"; Types: full custom
Name: "app"; Description: "Standalone application"; Types: full custom
[Files]
Source: "{#BuildDir}\VST3\MONO-POLY X.vst3\*"; DestDir: "{commoncf64}\VST3\MONO-POLY X.vst3"; Flags: recursesubdirs ignoreversion; Components: vst3
Source: "{#BuildDir}\Standalone\MONO-POLY X.exe"; DestDir: "{app}"; Flags: ignoreversion; Components: app
[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\MONO-POLY X.exe"; Components: app
