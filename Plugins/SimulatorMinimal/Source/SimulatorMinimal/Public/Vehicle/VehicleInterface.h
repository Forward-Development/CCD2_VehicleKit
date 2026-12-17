//------------------------------------------------------------------------------
// VehicleInterface.h
// Интерфейс для транспортного средства
//
// Copyright (c) 2022 Forward Development
// All rights reserved.
//
// Date:       08.08.23
// Author:     Кудрявцев Е.Б.
//------------------------------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "VehiclePhysicsInterface.h"
#include "UObject/Interface.h"
#include "VehicleInterface.generated.h"

class AActor;
class UMeshComponent;

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint), BlueprintType)
class UVehicleInterface : public UInterface
{
	GENERATED_BODY()
};

class SIMULATORMINIMAL_API IVehicleInterface
{
	GENERATED_IINTERFACE_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnAttachSignature, TScriptInterface<IVehicleInterface>, master, TScriptInterface<IVehicleInterface>, slave);

	DECLARE_DYNAMIC_DELEGATE_OneParam(FOnPhysicsInitializedAction, TScriptInterface<IVehiclePhysicsInterface>, physics);

	// NOTE Интерфейсные функции не должны быть чистыми. К тому же эта возможность вырезана в последующих версиях движка
	UFUNCTION(BlueprintCallable, Category = "VehicleInterface")
	virtual TScriptInterface<IVehiclePhysicsInterface>			GetPhysics() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehicleInterface")
	virtual TScriptInterface<IVehicleInterface>					GetMaster() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehicleInterface")
	virtual const TArray<TScriptInterface<IVehicleInterface>>&	GetAttachments() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasValidPhysics() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	SubscribeOnPhysicsInitialized(const FOnPhysicsInitializedAction& event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	UnsubscribeOnPhysicsInitialized(const FOnPhysicsInitializedAction& event) = 0;

	// broadcast only in master
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	SubscribeOnAttach(const FOnAttachSignature& onAttachAction) = 0;

	// broadcast only in master
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	SubscribeOnDetach(const FOnAttachSignature& onAttachAction) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	UnsubscribeOnAttach(const FOnAttachSignature& onAttachAction) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	UnsubscribeOnDetach(const FOnAttachSignature& onAttachAction) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	Attach(TScriptInterface<IVehicleInterface> attachment, FString configName) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	Detach(TScriptInterface<IVehicleInterface> attachment) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	IsGhost() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehicleInterface")
	virtual AActor*							GetActor() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehicleInterface")
	virtual UMeshComponent*					GetRootMesh() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehicleInterface")
	virtual const FTransform&				GetTransform() const = 0;
};
