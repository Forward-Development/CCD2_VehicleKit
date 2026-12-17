//------------------------------------------------------------------------------
// VehiclePhysicsInterface.h
// Интерфейс для взаимодействия с физической симуляцией автомобиля
//
// Copyright (c) 2023 Forward Development
// All rights reserved.
//
// Date:       26.07.23
// Author:     Кудрявцев Е.Б.
//------------------------------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "UObject/ScriptInterface.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Utils/OptionalValueFunctionLibrary.h"
#include "VehiclePhysicsInterface.generated.h"

class IVehicleInterface;
class UMeshComponent;
class UPrimitiveComponent;

// This class does not need to be modified.
UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint), BlueprintType)
class UVehiclePhysicsInterface : public UInterface
{
	GENERATED_BODY()
};

// Structure containing information about a vehicle collision.
USTRUCT(BlueprintType)
struct SIMULATORMINIMAL_API FVehicleCollisionInfo
{
	GENERATED_BODY()

	// Мировые координаты точки столкновения
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|Collision")
	FVector	Location = FVector::ZeroVector;

	// Нормаль поверхности в точке столкновения
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|Collision")
	FVector	Normal = FVector::ZeroVector;

	// Накопленный физический импульс
	// NOTE Включает в себя NormalImpulse и FrictionImpulse
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|Collision")
	FVector	AccumulatedImpulse = FVector::ZeroVector;

	// Дельта скорости точек столкновения
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|Collision")
	FVector	ContactDeltaVelocity = FVector::ZeroVector;

	// Глубина проникновения
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|Collision")
	double	PenetrationDepth = 0.0;

	// Компонент ТС, принявшый удар
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|Collision")
	UPrimitiveComponent*	SelfComponent = nullptr;

	// Компонент, с которым произошло столкновение
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|Collision")
	UPrimitiveComponent*	OtherComponent = nullptr;

};

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnVehicleCollision, TScriptInterface<IVehicleInterface>, vehicle, const FVehicleCollisionInfo&, info);

// Structure containing information about the status of a single wheel of the vehicle.
USTRUCT(BlueprintType)
struct SIMULATORMINIMAL_API FWheelContact
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	bool						HasContact = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	FVector						Position = FVector::ZeroVector;

	// rotation of the plane that orthogonal to normal of wheel contact
	// the axis X indicates the direction of forward movement
	// the axis Z indicates the direction of suspention up
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	FRotator					Rotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	UPhysicalMaterial*			Material = nullptr;

	// force applied to suspension from wheel, in wheel local coord sys
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	FVector						Force = FVector::ZeroVector;	

	// torque applied to suspension from wheel, in wheel local coord sys
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	FVector						Torque = FVector::ZeroVector;

	// slip velocity as { longitudinal slip velocity, lateral slip velocity, 0 }
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	FVector						SlipVelocity = FVector::ZeroVector;

	// slip vector on plane orthogonal to normal of wheel contact with magnitude of energy emitted per second
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	FVector						BurnoutPower = FVector::ZeroVector;

	// current contact patch area
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehiclePhysics|WheelContact")
	double						ContactPatchArea = 0.0;

};

class SIMULATORMINIMAL_API IVehiclePhysicsInterface
{
	GENERATED_IINTERFACE_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_ThreeParams(FOnInputBoolChange, TScriptInterface<IVehicleInterface>, vehicle, bool, prev, bool, curr);
	DECLARE_DYNAMIC_DELEGATE_ThreeParams(FOnInputIntChange, TScriptInterface<IVehicleInterface>, vehicle, int, prev, int, curr);
	DECLARE_DYNAMIC_DELEGATE_ThreeParams(FOnInputDoubleChange, TScriptInterface<IVehicleInterface>, vehicle, double, prev, double, curr);

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual TScriptInterface<IVehicleInterface>	GetVehicle() const = 0;

	// Возвращает опции создания объекта физической симуляции (VehicleLib)
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual TMap<FString, FString>&	GetOptions() = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual int			GetDetailCount() const = 0;

	// Returns -1 if no such detail found
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual int			GetDetailIndex(FName detailName) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FName		GetDetailName(int detailIndex) const = 0;

	// Returns index of root *physical* detail
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual int			GetRootDetailIndex() const = 0;

	// Returns true if this detail have representation in physical world
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool		IsDetailPhysical(int detailIndex) const = 0;

	// in world space
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FTransform	GetDetailTransform(int detailIndex) const = 0;		

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FBoxSphereBounds GetDetailLocalBounds(int detailIndex) const = 0;

	// Returns center of mass offset of the detail in local space
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FVector		GetDetailComOffset(int detailIndex) const = 0;

	// Sets center of mass offset of the detail in local space
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void		SetDetailComOffset(const FVector& offset, int detailIndex) = 0;

	// Returns center of mass of the detail in world space
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FVector		GetDetailCom(int detailIndex) const = 0;

	// Returns the linear velocity of the center of mass, in world space in cm/sec
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FVector		GetDetailLinearVelocity(int detailIndex) const = 0;

	// Sets linear velocity of given detail's center of mass, in world space (cm/sec)
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void		SetDetailLinearVelocity(const FVector& velocity, int detail) = 0;

	// Returns the angular velocity around the center of mass, in world space in rad/sec
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FVector		GetDetailAngularVelocity(int detailIndex) const = 0;

	// Sets angular velocity of given detail's center of mass, in world space (rad/sec)
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void		SetDetailAngularVelocity(const FVector& velocity, int detail) = 0;

	// Returns mass of given detail, in kg
	// Only works for physical details.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual double		GetDetailMass(int detailIndex) const = 0;

	// Returns MeshComponent of the detail with given index.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual UMeshComponent*	GetDetailMesh(int detailIndex) const = 0;

	// Returns number of wheels this vehicle has (VehicleLib::IWheel interface attached to VehicleLib::ISuspension)
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual int				GetWheelCount() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FWheelContact	GetWheelContact(int wheelIndex) const = 0;

	// Returns world space transform for wheel with given index. This is already translated into UE space and UE wheel local space.
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual FTransform		GetWheelTransform(int wheelIndex) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual double			GetWheelRadius(int wheelIndex) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual double			GetWheelWidth(int wheelIndex) const = 0;

	// Returns index of detail which is bound to given wheel
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual int				GetWheelDetailIndex(int wheelIndex) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics", meta = (input = "(IsSet=True,Value=False)"))
	virtual void	SetInputBool(FString name, FOptionalBool input, FName source = "Player") = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics", meta = (input = "(IsSet=True,Value=0)"))
	virtual void	SetInputInt(FString name, FOptionalInt input, FName source = "Player") = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics", meta = (input = "(IsSet=True,Value=0.0)"))
	virtual void	SetInputDouble(FString name, FOptionalDouble input, FName source = "Player") = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	SubscribeOnInputBool(FString name, FOnInputBoolChange event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	SubscribeOnInputInt(FString name, FOnInputIntChange event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	SubscribeOnInputDouble(FString name, FOnInputDoubleChange event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	UnsubscribeOnInputBool(FString name, FOnInputBoolChange event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	UnsubscribeOnInputInt(FString name, FOnInputIntChange event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	UnsubscribeOnInputDouble(FString name, FOnInputDoubleChange event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	SubscribeOnCollision(FOnVehicleCollision event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics|Event")
	virtual void	UnsubscribeOnCollision(FOnVehicleCollision event) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	SetStateBool(FString name, bool state) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	SetStateInt(FString name, int state) = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	SetStateDouble(FString name, double state) = 0;

	// Gets output from underlying vehicle simulator. NOTE Attachments output is not yet supported
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	GetOutputBool(FString name) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual int		GetOutputInt(FString name) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual double	GetOutputDouble(FString name) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual int		GetInputInt(FString name, FName source = "Player") const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	GetInputBool(FString name, FName source = "Player") const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual double	GetInputDouble(FString name, FName source = "Player") const = 0;

	// Return if bool input with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasInputBool(FString name, FName source = "Player") const = 0;

	// Return if int input with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasInputInt(FString name, FName source = "Player") const = 0;

	// Return if double input with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasInputDouble(FString name, FName source = "Player") const = 0;

	// Return if bool output with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasOutputBool(FString name) const = 0;

	// Return if int output with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasOutputInt(FString name) const = 0;

	// Return if double output with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasOutputDouble(FString name) const = 0;

	// Return if input with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasInput(FString name, FName source = "Player") const = 0;

	// Return if output with given name exists
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	HasOutput(FString name) const = 0;

	// Returns current collisions
	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual void	GetCollisions(TArray<FVehicleCollisionInfo>& collisions) const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehiclePhysics")
	virtual bool	IsSimulationStarted() const = 0;

	UFUNCTION(BlueprintCallable, Category = "VehicleInterface")
	virtual bool	IsFrozen() const = 0;
};
