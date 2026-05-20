#define AppName "Utopia Changer"
#define AppPublisher "UTOPIA"
#define AppURL ""
#define AppExeName "UtopiaChanger.exe"
#define AppVersion "1.0.0"

#define RuntimeArchiveUrl "https://www.dropbox.com/scl/fi/1xin37mhgirqygcmkjkup/UtopiaChanger.zip?rlkey=3vuwcg3pjt0hm7q2ijhu7remm&st=s1bcttah&dl=1"
#define WebView2RuntimeUrl "https://go.microsoft.com/fwlink/?linkid=2104706"
#define VCRedist2022Url "https://aka.ms/vs/17/release/vc_redist.x64.exe"
#define VCRedist2019Url "https://aka.ms/vs/16/release/vc_redist.x64.exe"
#define VCRedist2017Url "https://download.microsoft.com/download/3/2/2/3224E87D-A0EA-4E07-B84C-3F2D4A5152F0/vc_redist.x64.exe"
#define VCRedist2015Url "https://download.microsoft.com/download/9/3/F/93FCF1E7-E6A4-478B-96E7-D4B7D4D2B0F6/vc_redist.x64.exe"
#define VCRedist2013Url "https://download.microsoft.com/download/2/E/6/2E61CFA4-993B-4DD4-91DA-3737CD5CD6E3/vcredist_x64.exe"
#define VCRedist2012Url "https://download.microsoft.com/download/1/6/B/16B06F60-3B20-4FFA-BF3E-4372C8164D7A/vcredist_x64.exe"
#define VCRedist2010Url "https://download.microsoft.com/download/1/6/5/165255E7-1024-4D0A-B097-B6366F131116/vcredist_x64.exe"
#define VCRedist2008Url "https://download.microsoft.com/download/5/D/8/5D8C65CB-7527-4847-76C3-163E9EE1EDE5/vcredist_x64.exe"
#define DirectXUrl "https://download.microsoft.com/download/1/7/1/1718CCC4-9738-431A-8CCE-6536E954244B/dxwebsetup.exe"

[Setup]
AppId={{9E961F9C-7E7D-4E1B-8E44-2D24E7A3E9D2}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#AppPublisher}
AppPublisherURL={#AppURL}
AppSupportURL={#AppURL}
AppUpdatesURL={#AppURL}
DefaultDirName={autopf}\\{#AppName}
DefaultGroupName={#AppName}
DisableProgramGroupPage=no
OutputDir=.
OutputBaseFilename=UtopiaChangerSetup
SetupIconFile=..\\assets\\icon.ico
UninstallDisplayIcon={app}\\{#AppExeName}
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64

[Languages]
Name: "russian"; MessagesFile: "compiler:Languages\\Russian.isl"

[Tasks]
Name: "desktopicon"; Description: "Создать ярлык на рабочем столе"; GroupDescription: "Ярлыки:"; Flags: unchecked
Name: "startmenuicon"; Description: "Создать ярлык в меню Пуск"; GroupDescription: "Ярлыки:"; Flags: checkedonce

[Files]
; Основные файлы приложения (будут загружены из ZIP)
; UtopiaChanger.exe (будет загружен из ZIP, но для надежности добавим локальную копию)
Source: "..\bin\x64\Release\UtopiaChanger.exe"; DestDir: "{app}"; Flags: skipifsourcedoesntexist

[Icons]
Name: "{group}\\{#AppName}"; Filename: "{app}\\{#AppExeName}"; Tasks: startmenuicon
Name: "{commondesktop}\\{#AppName}"; Filename: "{app}\\{#AppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\\{#AppExeName}"; Description: "Запустить {#AppName}"; Flags: nowait postinstall skipifsilent

[Code]

function DownloadAndInstallComponents(): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;
  
  PS :=
    '& { ' +
    'Write-Host "Проверка и установка компонентов..." -ForegroundColor Green; ' +
    '$components = @(); ' +
    'NeedWebView2 = $false; ' +
    'NeedVCRedist = $false; ' +
    'NeedDirectX = $false; ' +
    '' +
    'Write-Host "Проверка WebView2 Runtime..." -NoNewline; ' +
    'try { ' +
    '  $regPath = ''HKLM:\SOFTWARE\WOW6432Node\Microsoft\EdgeUpdate\Clients\{F3017226-FE2A-4295-8BDF-00C3B1D7D61D}''; ' +
    '  if (Test-Path $regPath) { ' +
    '    $pv = Get-ItemProperty -Path $regPath -Name pv -ErrorAction SilentlyContinue; ' +
    '    if ($pv -and $pv.pv) { ' +
    '      Write-Host " [УСТАНОВЛЕН]" -ForegroundColor Green; ' +
    '    } else { ' +
    '      Write-Host " [НЕ НАЙДЕН]" -ForegroundColor Yellow; ' +
    '      $NeedWebView2 = $true; ' +
    '    } ' +
    '  } else { ' +
    '    Write-Host " [НЕ НАЙДЕН]" -ForegroundColor Yellow; ' +
    '    $NeedWebView2 = $true; ' +
    '  } ' +
    '} catch { ' +
    '  Write-Host " [ОШИБКА ПРОВЕРКИ]" -ForegroundColor Red; ' +
    '  $NeedWebView2 = $true; ' +
    '} ' +
    '' +
    'Write-Host "Проверка Visual C++ Redistributables..." -NoNewline; ' +
    'try { ' +
    '  $regPath = ''HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*''; ' +
    '  $installed = Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2015-2022*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  if ($installed) { ' +
    '    Write-Host " [УСТАНОВЛЕН]" -ForegroundColor Green; ' +
    '  } else { ' +
    '    Write-Host " [НЕ НАЙДЕН]" -ForegroundColor Yellow; ' +
    '    $NeedVCRedist = $true; ' +
    '  } ' +
    '} catch { ' +
    '  Write-Host " [ОШИБКА ПРОВЕРКИ]" -ForegroundColor Red; ' +
    '  $NeedVCRedist = $true; ' +
    '} ' +
    '' +
    'if ($NeedWebView2 -or $NeedVCRedist) { ' +
    '  Write-Host "" ; ' +
    '  Write-Host "Установка необходимых компонентов..." -ForegroundColor Cyan; ' +
    '  Write-Host "Это может занять несколько минут." -ForegroundColor Gray; ' +
    '  Write-Host "" ; ' +
    '  ' +
    '  if ($NeedWebView2) { ' +
    '    Write-Host "Загрузка WebView2 Runtime..." -NoNewline; ' +
    '    try { ' +
    '      $ProgressPreference = ''Continue''; ' +
    '      Invoke-WebRequest -Uri ''{#WebView2RuntimeUrl}'' -OutFile ''' + ExpandConstant('{tmp}') + '\MicrosoftEdgeWebView2RuntimeInstallerX64.exe'' -UseBasicParsing -TimeoutSec 30; ' +
    '      Write-Host " [ЗАГРУЖЕН]" -ForegroundColor Green; ' +
    '      Write-Host "Установка WebView2 Runtime..." -NoNewline; ' +
    '      $proc = Start-Process -FilePath ''' + ExpandConstant('{tmp}') + '\MicrosoftEdgeWebView2RuntimeInstallerX64.exe'' -ArgumentList ''/silent /install'' -Wait -PassThru; ' +
    '      if ($proc.ExitCode -eq 0) { ' +
    '        Write-Host " [УСТАНОВЛЕН]" -ForegroundColor Green; ' +
    '      } else { ' +
    '        Write-Host " [ОШИБКА: $($proc.ExitCode)]" -ForegroundColor Red; ' +
    '      } ' +
    '      Remove-Item ''' + ExpandConstant('{tmp}') + '\MicrosoftEdgeWebView2RuntimeInstallerX64.exe'' -Force -ErrorAction SilentlyContinue; ' +
    '    } catch { ' +
    '      Write-Host " [ОШИБКА]" -ForegroundColor Red; ' +
    '    } ' +
    '  } ' +
    '  ' +
    '  if ($NeedVCRedist) { ' +
    '    Write-Host "Загрузка Visual C++ Redistributable..." -NoNewline; ' +
    '    try { ' +
    '      $ProgressPreference = ''Continue''; ' +
    '      Invoke-WebRequest -Uri ''{#VCRedist2022Url}'' -OutFile ''' + ExpandConstant('{tmp}') + '\vc_redist.x64.exe'' -UseBasicParsing -TimeoutSec 30; ' +
    '      Write-Host " [ЗАГРУЖЕН]" -ForegroundColor Green; ' +
    '      Write-Host "Установка Visual C++ Redistributable..." -NoNewline; ' +
    '      $proc = Start-Process -FilePath ''' + ExpandConstant('{tmp}') + '\vc_redist.x64.exe'' -ArgumentList ''/quiet /norestart'' -Wait -PassThru; ' +
    '      if ($proc.ExitCode -eq 0) { ' +
    '        Write-Host " [УСТАНОВЛЕН]" -ForegroundColor Green; ' +
    '      } else { ' +
    '        Write-Host " [ОШИБКА: $($proc.ExitCode)]" -ForegroundColor Red; ' +
    '      } ' +
    '      Remove-Item ''' + ExpandConstant('{tmp}') + '\vc_redist.x64.exe'' -Force -ErrorAction SilentlyContinue; ' +
    '    } catch { ' +
    '      Write-Host " [ОШИБКА]" -ForegroundColor Red; ' +
    '    } ' +
    '  } ' +
    '  ' +
    '  Write-Host "" ; ' +
    '  Write-Host "Установка компонентов завершена!" -ForegroundColor Green; ' +
    '} else { ' +
    '  Write-Host "" ; ' +
    '  Write-Host "Все необходимые компоненты уже установлены!" -ForegroundColor Green; ' +
    '} ' +
    'exit 0 }';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_SHOW, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0);
  end;
end;

function DownloadFile(const Url, DestFile: string): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;
  PS :=
    '& { $ProgressPreference = ''SilentlyContinue''; ' +
    'Invoke-WebRequest -Uri ''' + Url + ''' -OutFile ''' + DestFile + ''' -UseBasicParsing }';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_HIDE, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0) and FileExists(DestFile);
  end;
end;

function NormalizeExtractedAppFiles(): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;

  PS :=
    '& { ' +
    '$root = ''' + ExpandConstant('{app}') + '''; ' +
    '$exeName = ''' + '{#AppExeName}' + '''; ' +
    '$targetExe = Join-Path $root $exeName; ' +
    '$found = Get-ChildItem -Path $root -Recurse -File -Filter $exeName -ErrorAction SilentlyContinue | Select-Object -First 1; ' +
    'if (-not $found) { exit 2 } ' +
    '$base = Split-Path $found.FullName -Parent; ' +
    'if ($base -ne $root) { ' +
    '  try { ' +
    '    robocopy $base $root /E /MOVE /NFL /NDL /NJH /NJS /NC /NS | Out-Null; ' +
    '  } catch { } ' +
    '} ' +
    'if (Test-Path $targetExe) { exit 0 } else { exit 3 } ' +
    '}';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_HIDE, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0);
  end;
end;

function ExtractZipToApp(const ArchiveFile: string): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;
  PS :=
    '& { $ProgressPreference = ''SilentlyContinue''; ' +
    'Expand-Archive -LiteralPath ''' + ArchiveFile + ''' -DestinationPath ''' + ExpandConstant('{app}') + ''' -Force }';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_HIDE, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0);
  end;
end;

function IsWebView2Installed(): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;
  PS :=
    '& { ' +
    'try { ' +
    '  $regPath = ''HKLM:\SOFTWARE\WOW6432Node\Microsoft\EdgeUpdate\Clients\{F3017226-FE2A-4295-8BDF-00C3B1D7D61D}''; ' +
    '  if (Test-Path $regPath) { ' +
    '    $pv = Get-ItemProperty -Path $regPath -Name pv -ErrorAction SilentlyContinue; ' +
    '    if ($pv -and $pv.pv) { exit 0 } ' +
    '  } ' +
    '  exit 1 ' +
    '} catch { ' +
    '  exit 1 ' +
    '} }';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_HIDE, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0);
  end;
end;

function IsVCRedistInstalled(): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;
  PS :=
    '& { ' +
    'try { ' +
    '  $regPath = ''HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*''; ' +
    '  $installed = Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2015-2022*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  if ($installed) { exit 0 } else { exit 1 } ' +
    '} catch { ' +
    '  exit 1 ' +
    '} }';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_HIDE, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0);
  end;
end;

function IsAllVCRedistsInstalled(): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;
  PS :=
    '& { ' +
    'try { ' +
    '  $regPath = ''HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*''; ' +
    '  $installed = @(); ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2022*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2019*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2017*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2015*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2013*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2012*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2010*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  $installed += Get-ItemProperty $regPath | Where-Object { $_.DisplayName -like ''*Visual C++ 2008*'' -and $_.DisplayName -like ''*x64*'' }; ' +
    '  if ($installed.Count -ge 5) { exit 0 } else { exit 1 } ' +
    '} catch { ' +
    '  exit 1 ' +
    '} }';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_HIDE, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0);
  end;
end;

function IsDirectXInstalled(): Boolean;
var
  ResultCode: Integer;
  PS: string;
begin
  Result := False;
  PS :=
    '& { ' +
    'try { ' +
    '  $dxFiles = @(''d3d9.dll'', ''d3d10.dll'', ''d3d11.dll'', ''d3d12.dll'', ''dxgi.dll''); ' +
    '  $sys32Path = ''C:\Windows\System32''; ' +
    '  $missing = 0; ' +
    '  foreach ($file in $dxFiles) { ' +
    '    if (-not (Test-Path (Join-Path $sys32Path $file))) { $missing++ } ' +
    '  } ' +
    '  if ($missing -le 1) { exit 0 } else { exit 1 } ' +
    '} catch { ' +
    '  exit 1 ' +
    '} }';

  if Exec('powershell.exe',
          '-NoProfile -ExecutionPolicy Bypass -Command "' + PS + '"',
          '', SW_HIDE, ewWaitUntilTerminated, ResultCode) then
  begin
    Result := (ResultCode = 0);
  end;
end;

procedure CurStepChanged(CurStep: TSetupStep);
var
  ArchivePath: string;
begin
  if CurStep = ssInstall then
  begin
    if not DownloadAndInstallComponents() then
    begin
    end;

    ArchivePath := ExpandConstant('{tmp}\UtopiaChanger.zip');

    if not DownloadFile('{#RuntimeArchiveUrl}', ArchivePath) then
    begin
      MsgBox('Не удалось скачать архив программы (ZIP).' + #13#10 + 'Проверьте интернет/ссылку Dropbox.', mbError, MB_OK);
      Abort;
    end;

    if not ExtractZipToApp(ArchivePath) then
    begin
      MsgBox('Не удалось распаковать архив программы (ZIP).', mbError, MB_OK);
      Abort;
    end;

    if not NormalizeExtractedAppFiles() then
    begin
      MsgBox('После распаковки не найден файл приложения: ' + '{#AppExeName}' + #13#10 + 'Проверь содержимое ZIP (внутри должен быть exe).', mbError, MB_OK);
      Abort;
    end;
  end;
end;
