$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$path = Join-Path $root 'Labs.vcxproj'
[xml]$project = Get-Content -LiteralPath $path
$ns = $project.DocumentElement.NamespaceURI
function Node($name, $value) {
    $n = $project.CreateElement($name, $ns)
    if ($null -ne $value) { $n.InnerText = $value }
    return ,$n
}
$sources = @(Get-ChildItem $root -Recurse -File | Where-Object {
    $_.FullName -notmatch '\\(\.vs|build|Debug|Release|x64|obj|bin)\\' -and ($_.Extension -in '.c', '.cpp' -or $_.Name -eq 'Practice_1')
} | Sort-Object FullName)
$configs = @()
$configurationGroup = $project.Project.ItemGroup | Where-Object Label -eq 'ProjectConfigurations'
$configurationGroup.RemoveAll()
$configurationGroup.SetAttribute('Label', 'ProjectConfigurations')
foreach ($old in @($project.Project.PropertyGroup | Where-Object Label -eq 'Configuration')) { [void]$project.Project.RemoveChild($old) }
foreach ($old in @($project.Project.ItemGroup | Where-Object { $_.ClCompile -or $_.ClInclude })) { [void]$project.Project.RemoveChild($old) }
foreach ($old in @($project.Project.PropertyGroup | Where-Object Label -eq 'StudyPrograms')) { [void]$project.Project.RemoveChild($old) }
$defaultImport = $project.Project.Import | Where-Object Project -like '*Default.props'
foreach ($file in $sources) {
    $relative = $file.FullName.Substring($root.Length + 1)
    if ([IO.File]::ReadAllText($file.FullName) -notmatch '\bmain\s*\(') { continue }
    $id = $relative -replace '\.[^.\\]+$', '' -replace '[^a-zA-Z0-9_]+', '_'
    foreach ($mode in 'Debug', 'Release') {
        $config = "$mode-$id"
        $configs += $config
        foreach ($platform in 'x64', 'Win32') {
            $n = Node 'ProjectConfiguration' $null
            $n.SetAttribute('Include', "$config|$platform")
            [void]$n.AppendChild((Node 'Configuration' $config))
            [void]$n.AppendChild((Node 'Platform' $platform))
            [void]$configurationGroup.AppendChild($n)
        }
        $n = Node 'PropertyGroup' $null
        $n.SetAttribute('Label', 'Configuration')
        $n.SetAttribute('Condition', "'`$(Configuration)'=='$config'")
        foreach ($entry in @(@('ConfigurationType','Application'), @('PlatformToolset','v145'), @('UseDebugLibraries', ($mode -eq 'Debug').ToString().ToLowerInvariant()), @('StudySource',$relative))) {
            [void]$n.AppendChild((Node $entry[0] $entry[1]))
        }
        [void]$project.Project.InsertAfter($n, $defaultImport)
    }
}
$props = Node 'PropertyGroup' $null
$props.SetAttribute('Label','StudyPrograms')
foreach ($entry in @(@('ProjectName','Algoritmization_and_programming'), @('OutDir','$(ProjectDir)build\$(Platform)\$(Configuration)\'), @('IntDir','$(OutDir)obj\'), @('TargetName','program'), @('LocalDebuggerWorkingDirectory','$(ProjectDir)$([System.IO.Path]::GetDirectoryName($(StudySource)))'))) { [void]$props.AppendChild((Node $entry[0] $entry[1])) }
[void]$project.Project.AppendChild($props)
foreach ($old in @($project.Project.ItemDefinitionGroup)) { [void]$project.Project.RemoveChild($old) }
foreach ($mode in 'Debug', 'Release') {
    $n = Node 'ItemDefinitionGroup' $null
    $n.SetAttribute('Condition', "`$(Configuration.StartsWith('$mode-'))")
    $cl = Node 'ClCompile' $null
    $define = if ($mode -eq 'Debug') { '_DEBUG' } else { 'NDEBUG' }
    $opt = if ($mode -eq 'Debug') { 'Disabled' } else { 'MaxSpeed' }
    foreach ($entry in @(@('WarningLevel','Level3'), @('PrecompiledHeader','NotUsing'), @('AdditionalOptions','/utf-8 %(AdditionalOptions)'), @('PreprocessorDefinitions',"$define;_CRT_SECURE_NO_WARNINGS;%(PreprocessorDefinitions)"), @('Optimization',$opt), @('DebugInformationFormat','ProgramDatabase'))) { [void]$cl.AppendChild((Node $entry[0] $entry[1])) }
    [void]$n.AppendChild($cl)
    $link = Node 'Link' $null
    [void]$link.AppendChild((Node 'SubSystem' 'Console'))
    [void]$link.AppendChild((Node 'GenerateDebugInformation' 'true'))
    [void]$n.AppendChild($link)
    [void]$project.Project.AppendChild($n)
}
$items = Node 'ItemGroup' $null
foreach ($file in $sources) {
    $relative = $file.FullName.Substring($root.Length + 1)
    $n = Node 'ClCompile' $null
    $n.SetAttribute('Include',$relative)
    $exclude = Node 'ExcludedFromBuild' 'true'
    $exclude.SetAttribute('Condition', "'`$(StudySource)'!='$relative'")
    [void]$n.AppendChild($exclude)
    $language = if ($file.Extension -eq '.cpp') { 'CompileAsCpp' } else { 'CompileAsC' }
    [void]$n.AppendChild((Node 'CompileAs' $language))
    [void]$items.AppendChild($n)
}
foreach ($file in (Get-ChildItem $root -Recurse -File -Filter '*.h' | Where-Object { $_.FullName -notmatch '\\(build|\.vs)\\' })) {
    $n = Node 'ClInclude' $null
    $n.SetAttribute('Include', $file.FullName.Substring($root.Length + 1))
    [void]$items.AppendChild($n)
}
[void]$project.Project.AppendChild($items)
$targets = $project.Project.Import | Where-Object Project -like '*Cpp.targets'
[void]$project.Project.RemoveChild($targets)
[void]$project.Project.AppendChild($targets)
$project.Save($path)
$filters = [Text.StringBuilder]::new()
[void]$filters.AppendLine('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup>')
$directories = @('Labs', 'learning', 'Practice')
foreach ($item in $items.ChildNodes) {
    $dir = Split-Path $item.GetAttribute('Include') -Parent
    while ($dir) { $directories += $dir; $dir = Split-Path $dir -Parent }
}
foreach ($dir in ($directories | Sort-Object -Unique)) {
    [void]$filters.AppendLine("<Filter Include=`"$([Security.SecurityElement]::Escape($dir))`" />")
}
[void]$filters.AppendLine('</ItemGroup><ItemGroup>')
foreach ($item in $items.ChildNodes) {
    $relative = $item.GetAttribute('Include')
    $dir = Split-Path $relative -Parent
    $escaped = [Security.SecurityElement]::Escape($relative)
    [void]$filters.AppendLine("<$($item.LocalName) Include=`"$escaped`"><Filter>$([Security.SecurityElement]::Escape($dir))</Filter></$($item.LocalName)>")
}
[void]$filters.AppendLine('</ItemGroup></Project>')
[IO.File]::WriteAllText((Join-Path $root 'Labs.vcxproj.filters'), $filters.ToString())
$guid = '{A0819013-7466-E9A1-141F-B54F267328D1}'
$lines = @('Microsoft Visual Studio Solution File, Format Version 12.00', '# Visual Studio Version 18', "Project(`"{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}`") = `"Algoritmization_and_programming`", `"Labs.vcxproj`", `"$guid`"", 'EndProject', 'Global', 'GlobalSection(SolutionConfigurationPlatforms) = preSolution')
foreach ($c in $configs) { foreach ($p in 'x64','Win32') { $lines += "$c|$p = $c|$p" } }
$lines += 'EndGlobalSection', 'GlobalSection(ProjectConfigurationPlatforms) = postSolution'
foreach ($c in $configs) { foreach ($p in 'x64','Win32') { $lines += "$guid.$c|$p.ActiveCfg = $c|$p", "$guid.$c|$p.Build.0 = $c|$p" } }
$lines += 'EndGlobalSection','EndGlobal'
[IO.File]::WriteAllLines((Join-Path $root 'Labs.sln'), $lines)
Write-Output "Updated one project, $($configs.Count / 2) programs."
