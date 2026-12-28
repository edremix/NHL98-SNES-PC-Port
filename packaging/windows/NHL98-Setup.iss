#ifndef PayloadDir
  #error PayloadDir must be defined
#endif
#ifndef BuildDir
  #error BuildDir must be defined
#endif
#ifdef BundleRom
  #define Variant "With-ROM"
#else
  #define Variant "Without-ROM"
#endif
[Setup]
AppId={{6FC06291-AF1B-4218-9231-9875DE29FA18}
AppName=NHL 98 SNES PC-Port by edremix
AppVersion=1.3.2
AppVerName=NHL 98 SNES PC-Port by edremix - Release 1.3.2
AppPublisher=edremix
VersionInfoDescription=NHL 98 SNES PC-Port by edremix - {#Variant} Setup
VersionInfoVersion=1.3.2.0
DefaultDirName={localappdata}\Programs\edremix\NHL98-Release-1.0
DisableDirPage=no
UsePreviousAppDir=yes
DefaultGroupName=NHL 98 by edremix
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir={#BuildDir}
OutputBaseFilename=NHL98-1.3.2-Windows-x64-Setup-{#Variant}
SetupIconFile={#PayloadDir}\nhl98.ico
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
DisableProgramGroupPage=yes
DisableWelcomePage=no
UninstallDisplayIcon={app}\NHL98Recomp.exe
CreateUninstallRegKey=not IsValidationMode
CloseApplications=yes
RestartApplications=no
SetupLogging=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Shortcuts:"; Flags: unchecked

[Dirs]
Name: "{app}\saves"; Flags: uninsneveruninstall

[Files]
Source: "{#PayloadDir}\nhl98.ico"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#PayloadDir}\NHL98Recomp.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#PayloadDir}\*.cmd"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#PayloadDir}\*.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#PayloadDir}\VERSION.txt"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#PayloadDir}\config.ini"; DestDir: "{app}"; Flags: onlyifdoesntexist uninsneveruninstall
Source: "{#PayloadDir}\keybinds.ini"; DestDir: "{app}"; Flags: onlyifdoesntexist uninsneveruninstall
Source: "{#PayloadDir}\Display\*"; DestDir: "{app}\Display"; Flags: recursesubdirs createallsubdirs onlyifdoesntexist uninsneveruninstall
Source: "{#PayloadDir}\licenses\*"; DestDir: "{app}\licenses"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "{#PayloadDir}\Documentation\{#Variant}\*"; DestDir: "{app}\Documentation"; Flags: recursesubdirs createallsubdirs ignoreversion
#ifdef BundleRom
Source: "{#RomFile}"; DestDir: "{app}\roms"; DestName: "NHL98-USA.sfc"; Flags: ignoreversion uninsneveruninstall
#else
Source: "{code:GetSelectedRom}"; DestDir: "{app}\roms"; DestName: "NHL98-USA.sfc"; Flags: external ignoreversion uninsneveruninstall
#endif

Source: "{#PayloadDir}\recomplauncher.json"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#PayloadDir}\achievements\nhl98-achievements.json"; DestDir: "{app}\achievements"; Flags: ignoreversion
Source: "{#PayloadDir}\achievements\README.md"; DestDir: "{app}\achievements"; Flags: ignoreversion

[Icons]
Name: "{group}\NHL 98"; Filename: "{app}\NHL98Recomp.exe"; Parameters: "--no-launcher"; WorkingDir: "{app}"; Check: not IsValidationMode
Name: "{group}\Installation and setup guide"; Filename: "{app}\Documentation\Installation.md"; Check: not IsValidationMode
Name: "{group}\Uninstall NHL 98"; Filename: "{uninstallexe}"; Check: not IsValidationMode
Name: "{autodesktop}\NHL 98 by edremix"; Filename: "{app}\NHL98Recomp.exe"; Parameters: "--no-launcher"; WorkingDir: "{app}"; Tasks: desktopicon; Check: not IsValidationMode

[Run]
Filename: "{app}\NHL98Recomp.exe"; Parameters: "--no-launcher"; WorkingDir: "{app}"; Description: "Launch NHL 98"; Flags: nowait postinstall skipifsilent unchecked

[Code]
const
  ExpectedHash = '8113c2cedafc8fd5a56c8638ae340fb275f263ff5c5e18d04dc6c3ebc5cfffee';
var
  RomPage: TInputFileWizardPage;
  SelectedRom: String;
  MigrationPage: TWizardPage;
  MigrationCheck: TNewCheckBox;
  MigrationEdit: TNewEdit;
  MigrationBrowse: TNewButton;
  MigrationConflict: TNewComboBox;
  MigrationInfo, MigrationNote: TNewStaticText;
  MigrationSource: String;

function IsValidationMode: Boolean;
begin
  Result := ExpandConstant('{param:VALIDATION|0}') = '1';
end;

function ValidateRom(const FileName: String): String;
begin
  Result := '';
  if (FileName = '') or not FileExists(FileName) then begin
    Result := 'Select your NHL 98 (USA) SNES ROM file before continuing.';
    Exit;
  end;
  try
    if Lowercase(GetSHA256OfFile(FileName)) <> ExpectedHash then
      Result := 'This file is not the supported NHL 98 (USA) ROM. Select the original, unmodified 2,097,152-byte image (.sfc or .smc). Headered, patched, other-region or other-game ROMs are not accepted.';
  except
    Result := 'The ROM could not be read. Choose an accessible local file and try again.';
  end;
end;

function MoveMigrationFile(ExistingFileName, NewFileName: String; Flags: LongWord): Boolean;
  external 'MoveFileExW@kernel32.dll stdcall';

function SaveFileName(const Name: String): Boolean;
var Extension: String;
begin
  Extension := Lowercase(ExtractFileExt(Name));
  Result := (Extension = '.sav') or (Extension = '.srm') or
    (Extension = '.state') or (Extension = '.bak') or (Extension = '.png');
end;

function FindSaveFolder(const Folder: String): String;
var Rec: TFindRec;
begin
  Result := '';
  if DirExists(AddBackslash(Folder) + 'saves') then begin
    Result := AddBackslash(Folder) + 'saves'; Exit;
  end;
  if FindFirst(AddBackslash(Folder) + '*', Rec) then begin
    try
      repeat
        if ((Rec.Attributes and $410) = 0) and SaveFileName(Rec.Name) then begin
          Result := Folder; Exit;
        end;
      until not FindNext(Rec);
    finally FindClose(Rec); end;
  end;
end;

function PreviousNHLFolder: String;
var Key, Candidate: String;
begin
  Result := '';
  Key := 'Software\Microsoft\Windows\CurrentVersion\Uninstall\{6FC06291-AF1B-4218-9231-9875DE29FA18}_is1';
  if RegQueryStringValue(HKCU64, Key, 'InstallLocation', Candidate) then
    if DirExists(Candidate) then begin Result := Candidate; Exit; end;
  if RegQueryStringValue(HKCU32, Key, 'InstallLocation', Candidate) then
    if DirExists(Candidate) then begin Result := Candidate; Exit; end;
  Candidate := ExpandConstant('{localappdata}\Programs\edremix\NHL98-Release-1.0');
  if DirExists(Candidate) then Result := Candidate;
end;

procedure MigrationToggle(Sender: TObject);
begin
  MigrationEdit.Enabled := MigrationCheck.Checked;
  MigrationBrowse.Enabled := MigrationCheck.Checked;
  MigrationConflict.Enabled := MigrationCheck.Checked;
end;

procedure BrowseMigration(Sender: TObject);
var Folder: String;
begin
  Folder := MigrationEdit.Text;
  if BrowseForFolder('Select the previous NHL 98 installation or saves folder', Folder, False) then
    MigrationEdit.Text := Folder;
end;

procedure CreateMigrationPage;
var Candidate, Requested: String;
begin
  Candidate := PreviousNHLFolder;

  Requested := ExpandConstant('{param:MIGRATEFROM|}');
  MigrationPage := CreateCustomPage(wpSelectTasks, 'Import existing saved games',
    'Optional: keep your progress when installing in a different folder');
  MigrationInfo := TNewStaticText.Create(WizardForm);
  MigrationInfo.Parent := MigrationPage.Surface;
  MigrationInfo.SetBounds(0, 0, MigrationPage.SurfaceWidth, ScaleY(48));
  MigrationInfo.WordWrap := True;
  if Candidate <> '' then MigrationInfo.Caption := 'Previous installation detected: ' + Candidate
  else MigrationInfo.Caption := 'No registered installation was found. You can still browse to a previous portable installation or its saves folder.';
  MigrationCheck := TNewCheckBox.Create(WizardForm);
  MigrationCheck.Parent := MigrationPage.Surface;
  MigrationCheck.SetBounds(0, ScaleY(55), MigrationPage.SurfaceWidth, ScaleY(24));
  MigrationCheck.Caption := 'Import saved games (the source folder is kept unchanged)';
  MigrationCheck.Checked := Requested <> '';
  MigrationCheck.OnClick := @MigrationToggle;
  MigrationEdit := TNewEdit.Create(WizardForm);
  MigrationEdit.Parent := MigrationPage.Surface;
  MigrationEdit.SetBounds(0, ScaleY(90), MigrationPage.SurfaceWidth - ScaleX(90), ScaleY(24));
  MigrationEdit.Text := Candidate;
  if Requested <> '' then MigrationEdit.Text := Requested;
  MigrationBrowse := TNewButton.Create(WizardForm);
  MigrationBrowse.Parent := MigrationPage.Surface;
  MigrationBrowse.SetBounds(MigrationPage.SurfaceWidth - ScaleX(82), ScaleY(89), ScaleX(82), ScaleY(26));
  MigrationBrowse.Caption := 'Browse...'; MigrationBrowse.OnClick := @BrowseMigration;
  MigrationConflict := TNewComboBox.Create(WizardForm);
  MigrationConflict.Parent := MigrationPage.Surface;
  MigrationConflict.SetBounds(0, ScaleY(135), MigrationPage.SurfaceWidth, ScaleY(24));
  MigrationConflict.Style := csDropDownList;
  MigrationConflict.Items.Add('Keep installed saves when names conflict');
  MigrationConflict.Items.Add('Use imported saves; back up installed copies first');
  MigrationConflict.ItemIndex := 0;
  if Lowercase(ExpandConstant('{param:MIGRATECONFLICT|keep}')) = 'replace' then
    MigrationConflict.ItemIndex := 1;
  MigrationNote := TNewStaticText.Create(WizardForm);
  MigrationNote.Parent := MigrationPage.Surface;
  MigrationNote.SetBounds(0, ScaleY(178), MigrationPage.SurfaceWidth, ScaleY(70));
  MigrationNote.WordWrap := True;
  MigrationNote.Caption := 'Only saved-game files are imported. ROMs and old configuration files are not copied. Conflicting files are retained under Migration-Backups. Existing saves in the chosen destination are always preserved during a normal in-place update.';
  MigrationToggle(nil);
end;

function ValidateMigration: String;
var Rec: TFindRec; Found: Boolean;
begin
  Result := ''; MigrationSource := '';
  if not MigrationCheck.Checked then Exit;
  if (Trim(MigrationEdit.Text) = '') or not DirExists(MigrationEdit.Text) then begin
    Result := 'Choose the previous installation or saves folder, or uncheck Import saved games.'; Exit;
  end;
  MigrationSource := FindSaveFolder(Trim(MigrationEdit.Text));
  if MigrationSource = '' then begin Result := 'No supported saved-game files were found in this folder.'; Exit; end;
  Found := False;
  if FindFirst(AddBackslash(MigrationSource) + '*', Rec) then begin
    try repeat
      if ((Rec.Attributes and $410) = 0) and SaveFileName(Rec.Name) then Found := True;
    until not FindNext(Rec); finally FindClose(Rec); end;
  end;
  if not Found then Result := 'The selected saves folder has no supported saved-game files.';
end;

function InitializeSetup: Boolean;
var Requested, Folder, RomError: String; Rec: TFindRec;
begin
  Result := True;
#ifndef BundleRom
  if WizardSilent then begin
    RomError := ValidateRom(ExpandConstant('{param:ROMFILE|}'));
    if RomError <> '' then begin
      Log(RomError);
      Result := False;
      Exit;
    end;
  end;
#endif
  Requested := ExpandConstant('{param:MIGRATEFROM|}');
  if not WizardSilent or (Requested = '') then Exit;
  Folder := FindSaveFolder(Requested);
  Result := False;
  if Folder <> '' then
    if FindFirst(AddBackslash(Folder) + '*', Rec) then begin
      try repeat
        if ((Rec.Attributes and $410) = 0) and SaveFileName(Rec.Name) then Result := True;
      until not FindNext(Rec); finally FindClose(Rec); end;
    end;
  if not Result then Log('Invalid migration source: no supported saved games.');
end;

procedure ImportSavedGames;
var Target, Backup, Incoming, SourceFile, TargetFile, BackupFile, StageFile, Report: String;
    Rec: TFindRec; Index, Imported, Kept, Identical: Integer; Existing: Boolean;
begin
  if not MigrationCheck.Checked then Exit;
  Target := ExpandConstant('{app}\saves');
  if CompareText(AddBackslash(ExpandFileName(MigrationSource)), AddBackslash(ExpandFileName(Target))) = 0 then begin
    Log('Saved games already reside in the selected destination; nothing was copied.'); Exit;
  end;
  Backup := ExpandConstant('{app}\Migration-Backups\') + GetDateTimeString('yyyymmdd-hhnnss', '-', ':');
  Index := 0;
  while DirExists(Backup + '-' + IntToStr(Index)) do Index := Index + 1;
  Backup := Backup + '-' + IntToStr(Index);
  Incoming := Backup + '\staging';
  if not ForceDirectories(Incoming) then RaiseException('Could not create save migration backup storage.');
  Imported := 0; Kept := 0; Identical := 0;
  if FindFirst(AddBackslash(MigrationSource) + '*', Rec) then begin
    try repeat
      if ((Rec.Attributes and $410) = 0) and SaveFileName(Rec.Name) then begin
        SourceFile := AddBackslash(MigrationSource) + Rec.Name;
        TargetFile := AddBackslash(Target) + Rec.Name;
        Existing := FileExists(TargetFile);
        if Existing and (GetSHA256OfFile(SourceFile) = GetSHA256OfFile(TargetFile)) then
          Identical := Identical + 1
        else if Existing and (MigrationConflict.ItemIndex = 0) then begin
          BackupFile := Backup + '\not-imported\' + Rec.Name;
          if not ForceDirectories(ExtractFileDir(BackupFile)) or not FileCopy(SourceFile, BackupFile, True) then
            RaiseException('Could not retain conflicting source save: ' + Rec.Name);
          Kept := Kept + 1;
        end else begin
          if Existing then begin
            BackupFile := Backup + '\previous\' + Rec.Name;
            if not ForceDirectories(ExtractFileDir(BackupFile)) or not FileCopy(TargetFile, BackupFile, True) then
              RaiseException('Could not back up the existing save: ' + Rec.Name);
          end;
          StageFile := AddBackslash(Incoming) + Rec.Name;
          if not FileCopy(SourceFile, StageFile, True) then RaiseException('Could not stage the save: ' + Rec.Name);
          if Existing then Index := 9 else Index := 8;
          if not MoveMigrationFile(StageFile, TargetFile, Index) then
            RaiseException('Could not install the save; previous copies are retained in Migration-Backups: ' + Rec.Name);
          Imported := Imported + 1;
        end;
      end;
    until not FindNext(Rec); finally FindClose(Rec); end;
  end;
  RemoveDir(Incoming);
  Report := 'NHL 98 saved-game migration' + #13#10 + 'Source: ' + MigrationSource + #13#10 +
    'Destination: ' + Target + #13#10 + 'Imported: ' + IntToStr(Imported) + #13#10 +
    'Kept installed conflicts: ' + IntToStr(Kept) + #13#10 + 'Identical: ' + IntToStr(Identical) + #13#10 +
    'Backups: ' + Backup + #13#10 + 'The source folder was not changed.' + #13#10;
  if not SaveStringToFile(ExpandConstant('{app}\migration-report.txt'), Report, False) then
    RaiseException('Saved games were copied, but the migration report could not be written.');
  Log(Report);
end;

procedure InitializeWizard;
begin
#ifdef BundleRom
  WizardForm.WelcomeLabel2.Caption := 'NHL 98 SNES PC-Port by edremix' + #13#10#13#10 +
    'Release 1.3.2 for Windows x64. This installer includes the verified NHL 98 (USA) ROM and copies it into the installation folder.';
#else
  WizardForm.WelcomeLabel2.Caption := 'NHL 98 SNES PC-Port by edremix' + #13#10#13#10 +
    'Release 1.3.2 for Windows x64. This installer does not include a ROM. Setup will ask for your existing NHL 98 (USA) ROM, verify it, and copy it into the installation folder.';
  RomPage := CreateInputFilePage(wpSelectDir, 'Select your NHL 98 ROM',
    'Where is your NHL 98 (USA) SNES ROM?',
    'Choose your existing original ROM. Setup verifies its SHA-256 hash and installs a copy. Your source file is left unchanged.');
  RomPage.Add('ROM file:', 'SNES ROM files (*.sfc;*.smc)|*.sfc;*.smc|All files (*.*)|*.*', '.sfc');
  RomPage.Values[0] := ExpandConstant('{param:ROMFILE|}');
  if (RomPage.Values[0] = '') and (PreviousNHLFolder <> '') then begin
    SelectedRom := AddBackslash(PreviousNHLFolder) + 'roms\NHL98-USA.sfc';
    if ValidateRom(SelectedRom) = '' then RomPage.Values[0] := SelectedRom;
  end;
#endif
  CreateMigrationPage;
end;

function NextButtonClick(CurPageID: Integer): Boolean;
var Error: String;
begin
  Result := True;
#ifndef BundleRom
  if CurPageID = RomPage.ID then begin
    SelectedRom := RomPage.Values[0];
    Error := ValidateRom(SelectedRom);
    if Error <> '' then begin
      MsgBox(Error, mbError, MB_OK);
      Result := False;
    end;
  end;
#endif
  if CurPageID = MigrationPage.ID then begin
    Error := ValidateMigration;
    if Error <> '' then begin MsgBox(Error, mbError, MB_OK); Result := False; end;
  end;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
begin
  Result := '';
#ifndef BundleRom
  SelectedRom := RomPage.Values[0];
  Result := ValidateRom(SelectedRom);
#endif
  if Result = '' then Result := ValidateMigration;
end;

function GetSelectedRom(Param: String): String;
begin
  Result := SelectedRom;
end;

procedure CurStepChanged(CurStep: TSetupStep);
var InstalledRom, ConfigFile: String;
begin
  if CurStep = ssPostInstall then begin
    InstalledRom := ExpandConstant('{app}\roms\NHL98-USA.sfc');
    if ValidateRom(InstalledRom) <> '' then
      RaiseException('Installed ROM verification failed. Setup cannot complete.');
    ConfigFile := ExpandConstant('{app}\rom.cfg');
    if not SaveStringToFile(ConfigFile, InstalledRom + #13#10, False) then
      RaiseException('Could not create rom.cfg in the installation folder.');
    Log('Verified installed ROM and wrote local rom.cfg.');
    ImportSavedGames;
  end;
end;

