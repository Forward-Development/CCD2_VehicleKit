using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using AutomationTool;
using EpicGames.Core;
using UnrealBuildTool;

/// <summary>
/// Stages non-uasset mod files (banks, configs, text, etc.) during DLC builds and outputs only the final .pak when archiving.
/// </summary>
public class ModStagingHandler : CustomStagingHandler
{
	private static readonly HashSet<string> ExcludedExtensions = new(StringComparer.OrdinalIgnoreCase)
	{
		".uasset",
		".umap",
		".uexp",
		".ubulk",
		".uptnl",
		".tmp",
		".bak"
	};

	private readonly Dictionary<string, List<(FileReference Source, StagedFileReference Dest)>> ModPakGroups = new(StringComparer.OrdinalIgnoreCase);

	/// <summary>
	/// Activates this handler only when packaging a valid DLC plugin.
	/// </summary>
	protected override bool TryInitialize(ProjectParams Params, DeploymentContext SC)
	{
		return Params.HasDLCName && Params.DLCFile != null && FileReference.Exists(Params.DLCFile);
	}

	/// <summary>
	/// Stages all non-cooked files from the DLC plugin's Content folder as UFS so UAT packs them into the DLC .pak.
	/// </summary>
	public override void GetFilesToStageForDLC(ProjectParams Params, DeploymentContext SC)
	{
		DirectoryReference ContentDir = DirectoryReference.Combine(Params.DLCFile.Directory, "Content");
		if (!DirectoryReference.Exists(ContentDir))
		{
			return;
		}

		List<FileReference> Files = SC.FindFilesToStage(ContentDir, StageFilesSearch.AllDirectories);
		foreach (FileReference File in Files)
		{
			string Ext = File.GetExtension();
			if (ExcludedExtensions.Contains(Ext))
			{
				continue;
			}

			SC.StageFile(StagedFileType.UFS, File);
		}

		StageLocalizationTargets(Params, SC);
		CollectModPakGroups(Params, SC);
	}

	private static void StageLocalizationTargets(ProjectParams Params, DeploymentContext SC)
	{
		DirectoryReference ProjectLocRoot = DirectoryReference.Combine(SC.ProjectRoot, "Content", "Localization");
		if (!DirectoryReference.Exists(ProjectLocRoot))
		{
			return;
		}

		string PluginName = Params.DLCFile.GetFileNameWithoutExtension();
		foreach (DirectoryReference TargetDir in DirectoryReference.EnumerateDirectories(ProjectLocRoot))
		{
			string TargetName = TargetDir.GetDirectoryName();
			if (TargetName.Equals("Game", StringComparison.OrdinalIgnoreCase)
				|| TargetName.Equals("Mods", StringComparison.OrdinalIgnoreCase))
			{
				continue;
			}

			StagedDirectoryReference DestDir = StagedDirectoryReference.Combine(
				SC.RelativeProjectRootForStage, "Plugins", PluginName, "Content", "Localization", TargetName);

			foreach (FileReference File in SC.FindFilesToStage(TargetDir, StageFilesSearch.AllDirectories))
			{
				string Ext = File.GetExtension();
				if (!Ext.Equals(".locmeta", StringComparison.OrdinalIgnoreCase)
					&& !Ext.Equals(".locres", StringComparison.OrdinalIgnoreCase))
				{
					continue;
				}

				SC.StageFile(StagedFileType.UFS, File, StagedFileReference.Combine(DestDir, File.MakeRelativeTo(TargetDir).Replace('\\', '/')));
			}
		}
	}

	private void CollectModPakGroups(ProjectParams Params, DeploymentContext SC)
	{
		ModPakGroups.Clear();

		string PluginName = Params.DLCFile.GetFileNameWithoutExtension();
		string ContentPrefix = $"{SC.ShortProjectName}/Plugins/{PluginName}/Content/";
		string LocPrefix = $"{ContentPrefix}Localization/";

		Dictionary<string, List<(FileReference Source, StagedFileReference Dest)>> ContentByMod = new(StringComparer.OrdinalIgnoreCase);
		Dictionary<string, List<(FileReference Source, StagedFileReference Dest)>> LocByMod = new(StringComparer.OrdinalIgnoreCase);

		foreach (KeyValuePair<StagedFileReference, FileReference> Entry in SC.FilesToStage.UFSFiles)
		{
			string StagedPath = Entry.Key.Name;
			if (StagedPath.Contains("/.", StringComparison.Ordinal))
			{
				continue;
			}

			if (StagedPath.StartsWith(LocPrefix, StringComparison.OrdinalIgnoreCase))
			{
				string TargetName = GetFirstSegment(StagedPath.Substring(LocPrefix.Length));
				if (!string.IsNullOrEmpty(TargetName))
				{
					AddToGroup(LocByMod, TargetName, Entry.Value, Entry.Key);
				}
				continue;
			}

			if (StagedPath.StartsWith(ContentPrefix, StringComparison.OrdinalIgnoreCase))
			{
				string ModName = GetFirstSegment(StagedPath.Substring(ContentPrefix.Length));
				if (!string.IsNullOrEmpty(ModName))
				{
					AddToGroup(ContentByMod, ModName, Entry.Value, Entry.Key);
				}
			}
		}

		foreach (KeyValuePair<string, List<(FileReference Source, StagedFileReference Dest)>> ModEntry in ContentByMod)
		{
			// Skip mod folders with no cooked assets (e.g. excluded via L_IGNORE).
			if (!ModEntry.Value.Any(Item => Item.Source.HasExtension(".uasset")))
			{
				continue;
			}

			List<(FileReference Source, StagedFileReference Dest)> PakEntries = new(ModEntry.Value);
			if (LocByMod.TryGetValue(ModEntry.Key, out List<(FileReference Source, StagedFileReference Dest)> LocEntries))
			{
				PakEntries.AddRange(LocEntries);
			}

			ModPakGroups[ModEntry.Key] = PakEntries;
		}

		// Prevent UAT from loose-copying or building a single monolithic Mods.pak; we pack per mod in PostStagingFileCopy.
		SC.FilesToStage.UFSFiles.Clear();
	}

	/// <summary>
	/// Packs each discovered mod folder into its own &lt;ModName&gt;.pak in a single UnrealPak invocation.
	/// </summary>
	public override void PostStagingFileCopy(ProjectParams Params, DeploymentContext SC)
	{
		if (ModPakGroups.Count == 0)
		{
			Console.WriteLine("ModStaging: No cooked mod folders found to pack.");
			return;
		}

		string PluginName = Params.DLCFile.GetFileNameWithoutExtension();
		DirectoryReference PaksDir = DirectoryReference.Combine(
			SC.RuntimeRootDir, SC.RelativeProjectRootForStage.Name, "Plugins", PluginName, "Content", "Paks", SC.FinalCookPlatform);
		DirectoryReference.CreateDirectory(PaksDir);

		foreach (FileReference OldPak in DirectoryReference.EnumerateFiles(PaksDir, "*.pak"))
		{
			FileReference.Delete(OldPak);
		}

		DirectoryReference ResponseDir = DirectoryReference.Combine(SC.ProjectRoot, "Intermediate", "ModPaks");
		DirectoryReference.CreateDirectory(ResponseDir);

		ConfigHierarchy GameConfig = ConfigCache.ReadHierarchy(
			ConfigHierarchyType.Game,
			DirectoryReference.FromFile(Params.RawProjectPath),
			SC.StageTargetPlatform.IniPlatformType,
			SC.CustomConfig);

		bool bCompressed = true;
		GameConfig.GetBool("/Script/UnrealEd.ProjectPackagingSettings", "bCompressed", out bCompressed);
		if (!GameConfig.GetString("/Script/UnrealEd.ProjectPackagingSettings", "PackageCompressionFormat", out string CompressionFormat) || string.IsNullOrEmpty(CompressionFormat))
		{
			CompressionFormat = "Oodle";
		}
		if (!GameConfig.GetString("/Script/UnrealEd.ProjectPackagingSettings", "PackageCompressionMethod", out string CompressionMethod) || string.IsNullOrEmpty(CompressionMethod))
		{
			CompressionMethod = "Kraken";
		}
		if (!GameConfig.GetInt32("/Script/UnrealEd.ProjectPackagingSettings", "PackageCompressionLevel_DebugDevelopment", out int CompressionLevel))
		{
			CompressionLevel = 4;
		}

		List<string> PakCommands = new();
		foreach (KeyValuePair<string, List<(FileReference Source, StagedFileReference Dest)>> ModGroup in ModPakGroups.OrderBy(K => K.Key, StringComparer.OrdinalIgnoreCase))
		{
			string ModName = ModGroup.Key;
			FileReference ResponseFile = FileReference.Combine(ResponseDir, $"PakList_{ModName}.txt");
			using (StreamWriter Writer = new(ResponseFile.FullName, false, new UTF8Encoding(false)))
			{
				foreach ((FileReference Source, StagedFileReference Dest) in ModGroup.Value)
				{
					string PakDest = SC.PakFileInternalRoot + Dest.Name.Replace('\\', '/');
					string Line = bCompressed
						? $"\"{Source.FullName}\" \"{PakDest}\" -compress"
						: $"\"{Source.FullName}\" \"{PakDest}\"";
					Writer.WriteLine(Line);
				}
			}

			FileReference OutputPak = FileReference.Combine(PaksDir, $"{ModName}.pak");
			PakCommands.Add($"\"{OutputPak.FullName}\" -create=\"{ResponseFile.FullName}\"");
			Console.WriteLine($"ModStaging: Queued {ModName}.pak ({ModGroup.Value.Count} files)");
		}

		FileReference CommandsFile = FileReference.Combine(ResponseDir, "PakCommands.txt");
		File.WriteAllLines(CommandsFile.FullName, PakCommands, new UTF8Encoding(false));

		FileReference UnrealPakExe = FileReference.Combine(
			SC.EngineRoot, "Binaries", HostPlatform.Current.HostEditorPlatform.ToString(), "UnrealPak.exe");

		StringBuilder Args = new();
		Args.Append(CommandUtils.MakePathSafeToUseWithCommandLine(Params.RawProjectPath.FullName));
		Args.Append(" -patchpaddingalign=2048");
		if (bCompressed)
		{
			Args.Append($" -compressionformats={CompressionFormat} -compresslevel={CompressionLevel} -compressmethod={CompressionMethod}");
		}
		Args.Append($" -platform={SC.FinalCookPlatform}");
		Args.Append($" -CreateMultiple={CommandUtils.MakePathSafeToUseWithCommandLine(CommandsFile.FullName)}");

		CommandUtils.RunAndLog(CommandUtils.CmdEnv, UnrealPakExe.FullName, Args.ToString(), Options: CommandUtils.ERunOptions.Default | CommandUtils.ERunOptions.UTF8Output);
	}

	private static void AddToGroup(
		Dictionary<string, List<(FileReference Source, StagedFileReference Dest)>> Map,
		string Key,
		FileReference Source,
		StagedFileReference Dest)
	{
		if (!Map.TryGetValue(Key, out List<(FileReference Source, StagedFileReference Dest)> List))
		{
			List = new List<(FileReference Source, StagedFileReference Dest)>();
			Map[Key] = List;
		}
		List.Add((Source, Dest));
	}

	private static string GetFirstSegment(string RelativePath)
	{
		int Slash = RelativePath.IndexOf('/');
		return Slash > 0 ? RelativePath.Substring(0, Slash) : null;
	}

	/// <summary>
	/// Replaces the full staged archive list with only the final DLC .pak at the archive root.
	/// </summary>
	public override void GetFilesToArchive(ProjectParams Params, DeploymentContext SC)
	{
		List<string> PakSources = SC.ArchivedFiles.Keys
			.Where(PathStr => PathStr.EndsWith(".pak", StringComparison.OrdinalIgnoreCase))
			.ToList();
		if (PakSources.Count == 0)
		{
			return;
		}

		SC.ArchivedFiles.Clear();
		foreach (string PakSource in PakSources)
		{
			SC.ArchivedFiles.Add(PakSource, Path.GetFileName(PakSource));
		}
	}
}
