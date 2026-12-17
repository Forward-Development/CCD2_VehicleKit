//------------------------------------------------------------------------------
// OptionalValueFunctionLibrary.h
// Библиотека опциональных значений
//
// Copyright (c) 2025 Forward Development
// All rights reserved.
//
// Date:       22.09.25
// Author:     Гурко М.А.
//------------------------------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OptionalValueFunctionLibrary.generated.h"


USTRUCT()
struct SIMULATORMINIMAL_API FOptionalBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Optional", meta = (InlineEditConditionToggle))
	bool	IsSet = false;

};

USTRUCT(BlueprintType, meta = (HasNativeMake = "/Script/SimulatorMinimal.OptionalValueFunctionLibrary.MakeOptionalDouble"))
struct SIMULATORMINIMAL_API FOptionalDouble : public FOptionalBase
{
	GENERATED_BODY()

	FOptionalDouble() = default;
	FOptionalDouble(bool isSet, double value) : FOptionalBase{isSet}, Value(value) {}
	FOptionalDouble(double value) : FOptionalDouble(true, value) {}
	FOptionalDouble(const TOptional<double>& value) : FOptionalDouble(value.IsSet(), value.Get(0.0)) {}

	operator TOptional<double>() const
	{
		return IsSet ? TOptional<double>(Value) : TOptional<double>();
	}

	UPROPERTY(EditAnywhere, Category = "Optional", meta = (EditCondition = "IsSet"))
	double	Value = 0.0;

};

USTRUCT(BlueprintType, meta = (HasNativeMake = "/Script/SimulatorMinimal.OptionalValueFunctionLibrary.MakeOptionalInt"))
struct SIMULATORMINIMAL_API FOptionalInt : public FOptionalBase
{
	GENERATED_BODY()

	FOptionalInt() = default;
	FOptionalInt(bool isSet, int32 value) : FOptionalBase{isSet}, Value(value) {}
	FOptionalInt(int32 value) : FOptionalInt(true, value) {}
	FOptionalInt(const TOptional<int32>& value) : FOptionalInt(value.IsSet(), value.Get(0)) {}

	operator TOptional<int32>() const
	{
		return IsSet ? TOptional<int32>(Value) : TOptional<int32>();
	}

	UPROPERTY(EditAnywhere, Category = "Optional", meta = (EditCondition = "IsSet"))
	int32	Value = 0;

};

USTRUCT(BlueprintType, meta = (HasNativeMake = "/Script/SimulatorMinimal.OptionalValueFunctionLibrary.MakeOptionalBool"))
struct SIMULATORMINIMAL_API FOptionalBool : public FOptionalBase
{
	GENERATED_BODY()

	FOptionalBool() = default;
	FOptionalBool(bool isSet, bool value) : FOptionalBase{isSet}, Value(value) {}
	FOptionalBool(bool value) : FOptionalBool(true, value) {}
	FOptionalBool(const TOptional<bool>& value) : FOptionalBool(value.IsSet(), value.Get(false)) {}

	operator TOptional<bool>() const
	{
		return IsSet ? TOptional<bool>(Value) : TOptional<bool>();
	}

	UPROPERTY(EditAnywhere, Category = "Optional", meta = (EditCondition = "IsSet"))
	bool	Value = false;

};

USTRUCT(BlueprintType, meta = (HasNativeMake = "/Script/SimulatorMinimal.OptionalValueFunctionLibrary.MakeOptionalVector"))
struct SIMULATORMINIMAL_API FOptionalVector : public FOptionalBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Optional", meta = (EditCondition = "IsSet"))
	FVector	Value = FVector::ZeroVector;

};

USTRUCT(BlueprintType, meta = (HasNativeMake = "/Script/SimulatorMinimal.OptionalValueFunctionLibrary.MakeOptionalTransform"))
struct SIMULATORMINIMAL_API FOptionalTransform : public FOptionalBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Optional", meta = (EditCondition = "IsSet"))
	FTransform	Value = FTransform::Identity;

};

UCLASS()
class SIMULATORMINIMAL_API UOptionalValueFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	// Getters

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Get Value or Default", BlueprintAutocast))
	static double	GetDoubleValueOrDefault(const FOptionalDouble& optional, double defaultValue = 0.0);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Get Value or Default", BlueprintAutocast))
	static int32	GetIntValueOrDefault(const FOptionalInt& optional, int32 defaultValue = 0);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Get Value or Default", BlueprintAutocast))
	static bool		GetBoolValueOrDefault(const FOptionalBool& optional, bool defaultValue = false);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Get Value or Default", BlueprintAutocast))
	static FVector	GetVectorValueOrDefault(const FOptionalVector& optional, FVector defaultValue = FVector::ZeroVector);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Get Value or Default", BlueprintAutocast))
	static FTransform	GetTransformValueOrDefault(const FOptionalTransform& optional, FTransform defaultValue);
	// //

	// Set checkers

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Is Value Set"))
	static bool		IsDoubleValueSet(const FOptionalDouble& optional);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Is Value Set"))
	static bool		IsIntValueSet(const FOptionalInt& optional);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Is Value Set"))
	static bool		IsBoolValueSet(const FOptionalBool& optional);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Is Value Set"))
	static bool		IsVectorValueSet(const FOptionalVector& optional);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Is Value Set"))
	static bool		IsTransformValueSet(const FOptionalTransform& optional);

	// //

	// Branched getters

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Get Value if Set", ExpandBoolAsExecs = "ReturnValue"))
	static bool		GetDoubleValueIfSet(const FOptionalDouble& optional, double& value);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Get Value if Set", ExpandBoolAsExecs = "ReturnValue"))
	static bool		GetIntValueIfSet(const FOptionalInt& optional, int32& value);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Get Value if Set", ExpandBoolAsExecs = "ReturnValue"))
	static bool		GetBoolValueIfSet(const FOptionalBool& optional, bool& value);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Get Value if Set", ExpandBoolAsExecs = "ReturnValue"))
	static bool		GetVectorValueIfSet(const FOptionalVector& optional, FVector& value);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Get Value if Set", ExpandBoolAsExecs = "ReturnValue"))
	static bool		GetTransformValueIfSet(const FOptionalTransform& optional, FTransform& value);

	// //

	// Setters

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Set Value"))
	static void		SetDoubleValue(UPARAM(Ref) FOptionalDouble& optional, double value = 0.0);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Set Value"))
	static void		SetIntValue(UPARAM(Ref) FOptionalInt& optional, int value = 0);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Set Value"))
	static void		SetBoolValue(UPARAM(Ref) FOptionalBool& optional, bool value = false);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Set Value"))
	static void		SetVectorValue(UPARAM(Ref) FOptionalVector& optional, FVector value = FVector::ZeroVector);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Set Value"))
	static void		SetTransformValue(UPARAM(Ref) FOptionalTransform& optional, FTransform value);

	// //

	// Resetters

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Reset Value"))
	static void		ResetDoubleValue(UPARAM(Ref) FOptionalDouble& optional);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Reset Value"))
	static void		ResetIntValue(UPARAM(Ref) FOptionalInt& optional);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Reset Value"))
	static void		ResetBoolValue(UPARAM(Ref) FOptionalBool& optional);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Reset Value"))
	static void		ResetVectorValue(UPARAM(Ref) FOptionalVector& optional);

	UFUNCTION(BlueprintCallable, Category = "Optional", meta = (DisplayName = "Reset Value"))
	static void		ResetTransformValue(UPARAM(Ref) FOptionalTransform& optional);

	// //

	// Empty makers

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalDouble	MakeEmptyOptionalDouble();

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalInt		MakeEmptyOptionalInt();

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalBool	MakeEmptyOptionalBool();

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalVector	MakeEmptyOptionalVector();

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalTransform	MakeEmptyOptionalTransform();

	// //

	// Makers with value

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalDouble	MakeOptionalDouble(double value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalInt		MakeOptionalInt(int32 value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalBool	MakeOptionalBool(bool value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalVector	MakeOptionalVector(FVector value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (NativeMakeFunc))
	static FOptionalTransform	MakeOptionalTransform(FTransform value);

	// //

	// Converters

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Convert to Optional", CompactNodeTitle = "->", BlueprintAutocast))
	static FOptionalDouble	ConvertDoubleToOptional(double value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Convert to Optional", CompactNodeTitle = "->", BlueprintAutocast))
	static FOptionalInt		ConvertIntToOptional(int32 value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Convert to Optional", CompactNodeTitle = "->", BlueprintAutocast))
	static FOptionalBool	ConvertBoolToOptional(bool value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Convert to Optional", CompactNodeTitle = "->", BlueprintAutocast))
	static FOptionalVector	ConvertVectorToOptional(FVector value);

	UFUNCTION(BlueprintPure, Category = "Optional", meta = (DisplayName = "Convert to Optional", CompactNodeTitle = "->", BlueprintAutocast))
	static FOptionalTransform	ConvertTransformToOptional(FTransform value);

	// //

};
