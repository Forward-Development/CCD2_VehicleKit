#include "Utils/OptionalValueFunctionLibrary.h"


double UOptionalValueFunctionLibrary::GetDoubleValueOrDefault(const FOptionalDouble& optional, double defaultValue)
{
	return optional.IsSet ? optional.Value : defaultValue;
}
//-----------------------------------------------------------------------------------------------------------
int32 UOptionalValueFunctionLibrary::GetIntValueOrDefault(const FOptionalInt& optional, int32 defaultValue)
{
	return optional.IsSet ? optional.Value : defaultValue;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::GetBoolValueOrDefault(const FOptionalBool& optional, bool defaultValue)
{
	return optional.IsSet ? optional.Value : defaultValue;
}
//-----------------------------------------------------------------------------------------------------------
FVector UOptionalValueFunctionLibrary::GetVectorValueOrDefault(const FOptionalVector& optional, FVector defaultValue)
{
	return optional.IsSet ? optional.Value : defaultValue;
}
//-----------------------------------------------------------------------------------------------------------
FTransform	UOptionalValueFunctionLibrary::GetTransformValueOrDefault(const FOptionalTransform& optional, FTransform defaultValue)
{
	return optional.IsSet ? optional.Value : defaultValue;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::IsDoubleValueSet(const FOptionalDouble& optional)
{
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::IsIntValueSet(const FOptionalInt& optional)
{
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::IsBoolValueSet(const FOptionalBool& optional)
{
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::IsVectorValueSet(const FOptionalVector& optional)
{
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::IsTransformValueSet(const FOptionalTransform& optional)
{
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::GetDoubleValueIfSet(const FOptionalDouble& optional, double& value)
{
	value = optional.Value;
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::GetIntValueIfSet(const FOptionalInt& optional, int32& value)
{
	value = optional.Value;
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::GetBoolValueIfSet(const FOptionalBool& optional, bool& value)
{
	value = optional.Value;
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::GetVectorValueIfSet(const FOptionalVector& optional, FVector& value)
{
	value = optional.Value;
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
bool UOptionalValueFunctionLibrary::GetTransformValueIfSet(const FOptionalTransform& optional, FTransform& value)
{
	value = optional.Value;
	return optional.IsSet;
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::SetDoubleValue(UMETA(Ref)FOptionalDouble& optional, double value)
{
	optional.Value = value;
	optional.IsSet = true;
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::SetIntValue(UMETA(Ref)FOptionalInt& optional, int value)
{
	optional.Value = value;
	optional.IsSet = true;
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::SetBoolValue(UMETA(Ref)FOptionalBool& optional, bool value)
{
	optional.Value = value;
	optional.IsSet = true;
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::SetVectorValue(UPARAM(Ref)FOptionalVector& optional, FVector value)
{
	optional.Value = value;
	optional.IsSet = true;
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::SetTransformValue(UPARAM(Ref) FOptionalTransform& optional, FTransform value)
{
	optional.Value = value;
	optional.IsSet = true;
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::ResetDoubleValue(UMETA(Ref)FOptionalDouble& optional)
{
	optional = MakeEmptyOptionalDouble();
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::ResetIntValue(UMETA(Ref)FOptionalInt& optional)
{
	optional = MakeEmptyOptionalInt();
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::ResetBoolValue(UMETA(Ref)FOptionalBool& optional)
{
	optional = MakeEmptyOptionalBool();
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::ResetVectorValue(UPARAM(Ref)FOptionalVector& optional)
{
	optional = MakeEmptyOptionalVector();
}
//-----------------------------------------------------------------------------------------------------------
void UOptionalValueFunctionLibrary::ResetTransformValue(UPARAM(Ref) FOptionalTransform& optional)
{
	optional = MakeEmptyOptionalTransform();
}
//-----------------------------------------------------------------------------------------------------------
FOptionalDouble UOptionalValueFunctionLibrary::MakeEmptyOptionalDouble()
{
	return FOptionalDouble();
}
//-----------------------------------------------------------------------------------------------------------
FOptionalInt UOptionalValueFunctionLibrary::MakeEmptyOptionalInt()
{
	return FOptionalInt();
}
//-----------------------------------------------------------------------------------------------------------
FOptionalBool UOptionalValueFunctionLibrary::MakeEmptyOptionalBool()
{
	return FOptionalBool();
}
//-----------------------------------------------------------------------------------------------------------
FOptionalVector UOptionalValueFunctionLibrary::MakeEmptyOptionalVector()
{
	return FOptionalVector();
}
FOptionalTransform UOptionalValueFunctionLibrary::MakeEmptyOptionalTransform()
{
	return FOptionalTransform();
}
//-----------------------------------------------------------------------------------------------------------
FOptionalDouble UOptionalValueFunctionLibrary::MakeOptionalDouble(double value)
{
	return { true, value };
}
//-----------------------------------------------------------------------------------------------------------
FOptionalInt UOptionalValueFunctionLibrary::MakeOptionalInt(int32 value)
{
	return { true, value };
}
//-----------------------------------------------------------------------------------------------------------
FOptionalBool UOptionalValueFunctionLibrary::MakeOptionalBool(bool value)
{
	return { true, value };
}
//-----------------------------------------------------------------------------------------------------------
FOptionalVector UOptionalValueFunctionLibrary::MakeOptionalVector(FVector value)
{
	return { true, value };
}
//-----------------------------------------------------------------------------------------------------------
FOptionalTransform UOptionalValueFunctionLibrary::MakeOptionalTransform(FTransform value)
{
	return { true, value };
}
//-----------------------------------------------------------------------------------------------------------
FOptionalDouble UOptionalValueFunctionLibrary::ConvertDoubleToOptional(double value)
{
	return MakeOptionalDouble(value);
}
//-----------------------------------------------------------------------------------------------------------
FOptionalInt UOptionalValueFunctionLibrary::ConvertIntToOptional(int32 value)
{
	return MakeOptionalInt(value);
}
//-----------------------------------------------------------------------------------------------------------
FOptionalBool UOptionalValueFunctionLibrary::ConvertBoolToOptional(bool value)
{
	return MakeOptionalBool(value);
}
//-----------------------------------------------------------------------------------------------------------
FOptionalVector UOptionalValueFunctionLibrary::ConvertVectorToOptional(FVector value)
{
	return MakeOptionalVector(value);
}
//-----------------------------------------------------------------------------------------------------------
FOptionalTransform UOptionalValueFunctionLibrary::ConvertTransformToOptional(FTransform value)
{
	return MakeOptionalTransform(value);
}