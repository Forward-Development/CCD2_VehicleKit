#include "Assets/SimulatorMinimalAssetUtils.h"

#include "Assets/AssetMeshBoundData.h"
#include "Framework/Application/SlateApplication.h"
#include "Framework/Notifications/NotificationManager.h"
#include "MeshDescription.h"
#include "Widgets/Notifications/SNotificationList.h"

namespace
{
	void NotifyEditorWarning(const FString& message)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s"), *message);

		if (FSlateApplication::IsInitialized())
		{
			FNotificationInfo info(FText::FromString(message));
			info.ExpireDuration = 8.0f;
			info.bUseLargeFont = false;
			FSlateNotificationManager::Get().AddNotification(info);
		}
	}
}

//-------------------------------------------------------------------------------
void USimulatorMinimalAssetUtils::AddUVChannelTo(UStaticMesh* mesh, int uvChannel)
{
	if (!mesh) return;

	for (int i = 0; i < mesh->GetNumLODs(); ++i)
	{
		for (auto channel = mesh->GetNumUVChannels(i); channel < uvChannel + 1; ++channel)
		{
			mesh->AddUVChannel(i);
		}
	}
}
//-------------------------------------------------------------------------------
void USimulatorMinimalAssetUtils::GenerateUVsByVertexLocation(UStaticMesh* mesh, int uvChannel)
{
	if (!mesh || mesh->GetNumLODs() == 0) return;

	FMeshDescription* mainDesc = mesh->GetMeshDescription(0);
	if (!mainDesc || mainDesc->VertexInstances().Num() == 0) return;

	FVector minPos(FLT_MAX, FLT_MAX, FLT_MAX);
	FVector maxPos(-FLT_MAX, -FLT_MAX, -FLT_MAX);

	for (auto vertexInstanceId : mainDesc->VertexInstances().GetElementIDs())
	{
		auto pos = mainDesc->GetVertexPosition(mainDesc->GetVertexInstanceVertex(vertexInstanceId));

		minPos.X = FMath::Min(minPos.X, static_cast<double>(pos.X));
		minPos.Y = FMath::Min(minPos.Y, static_cast<double>(pos.Y));
		minPos.Z = FMath::Min(minPos.Z, static_cast<double>(pos.Z));

		maxPos.X = FMath::Max(maxPos.X, static_cast<double>(pos.X));
		maxPos.Y = FMath::Max(maxPos.Y, static_cast<double>(pos.Y));
		maxPos.Z = FMath::Max(maxPos.Z, static_cast<double>(pos.Z));
	}

	FVector2D min(minPos.X, minPos.Y);
	FVector2D max(maxPos.X, maxPos.Y);

	float width = static_cast<float>(max.X - min.X);
	float height = static_cast<float>(max.Y - min.Y);
	float depth = static_cast<float>(maxPos.Z - minPos.Z);

	if (width <= KINDA_SMALL_NUMBER || height <= KINDA_SMALL_NUMBER)
	{
		NotifyEditorWarning(FString::Printf(
			TEXT("GenerateUVsByVertexLocation: StaticMesh '%s' has degenerate XY bounds (%.2f x %.2f). Orient the mesh in the local XY plane before generating UVs."),
			*mesh->GetName(), width, height));
		return;
	}

	if (depth > FMath::Max(width, height))
	{
		NotifyEditorWarning(FString::Printf(
			TEXT("GenerateUVsByVertexLocation: StaticMesh '%s' Z extent (%.1f) exceeds XY (%.1f x %.1f). For rain drops, orient window meshes in the local XY plane (Z = glass normal)."),
			*mesh->GetName(), depth, width, height));
	}

	if (mesh->IsNaniteEnabled())
	{
		NotifyEditorWarning(FString::Printf(
			TEXT("GenerateUVsByVertexLocation: StaticMesh '%s' has Nanite enabled. Disable Nanite on window glass meshes for rain drops to work properly."),
			*mesh->GetName()));
	}

	if (mesh->GetLightMapCoordinateIndex() == uvChannel)
	{
		mesh->SetLightMapCoordinateIndex(0);
	}

	TArray<const FMeshDescription*> descriptions;
	for (int i = 0; i < mesh->GetNumLODs(); ++i)
	{
		if (i < mesh->GetNumSourceModels())
		{
			FStaticMeshSourceModel& sourceModel = mesh->GetSourceModel(i);
			if (sourceModel.BuildSettings.bGenerateLightmapUVs && sourceModel.BuildSettings.DstLightmapIndex == uvChannel)
			{
				sourceModel.BuildSettings.bGenerateLightmapUVs = false;
			}
		}

		auto desc = mesh->GetMeshDescription(i);
		if (!desc) continue;

		descriptions.Add(desc);

		TMap<FVertexInstanceID, FVector2D> texCoords;
		for (auto vertexInstanceId : desc->VertexInstances().GetElementIDs())
		{
			auto pos = desc->GetVertexPosition(desc->GetVertexInstanceVertex(vertexInstanceId));
			texCoords.Add(vertexInstanceId, FVector2D((pos.X - min.X) / width, (pos.Y - min.Y) / height));
		}

		mesh->SetUVChannel(i, uvChannel, texCoords);
	}

	UAssetMeshBoundData* boundData = Cast<UAssetMeshBoundData>(mesh->GetAssetUserDataOfClass(UAssetMeshBoundData::StaticClass()));
	if (boundData == nullptr)
	{
		boundData = NewObject<UAssetMeshBoundData>(mesh);
		mesh->AddAssetUserData(boundData);
	}

	boundData->MinBound = min;
	boundData->MaxBound = max;

	mesh->bAllowCPUAccess = true;

	UStaticMesh::FBuildMeshDescriptionsParams params;
	mesh->BuildFromMeshDescriptions(descriptions, params);
	mesh->MarkPackageDirty();
}