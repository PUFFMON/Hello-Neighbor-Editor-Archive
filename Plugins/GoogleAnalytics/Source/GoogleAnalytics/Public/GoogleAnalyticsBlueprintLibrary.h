#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GoogleAnalyticsBlueprintLibrary.generated.h"

USTRUCT(BlueprintType)
struct FCustomDimension
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Google Analytics")
	int32 Index;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Google Analytics")
	FString Value;

	FCustomDimension() : Index(0) {}
};

USTRUCT(BlueprintType)
struct FCustomMetric
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Google Analytics")
	int32 Index;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Google Analytics")
	float Value;

	FCustomMetric() : Index(0), Value(0.0f) {}
};

/** Every function here does nothing: no data ever leaves the PC. */
UCLASS()
class GOOGLEANALYTICS_API UGoogleAnalyticsBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Google Analytics", meta = (AutoCreateRefTerm = "CustomDimensions,CustomMetrics"))
	static void RecordGoogleScreen(const FString& ScreenName, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics);

	UFUNCTION(BlueprintCallable, Category = "Google Analytics", meta = (AutoCreateRefTerm = "CustomDimensions,CustomMetrics"))
	static void RecordGoogleEvent(const FString& EventCategory, const FString& EventAction, const FString& EventLabel, const int32 EventValue, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics);

	static void RecordGoogleEvent(const FString& EventCategory, const FString& EventAction, const FString& EventLabel, const int32 EventValue);

	UFUNCTION(BlueprintCallable, Category = "Google Analytics", meta = (AutoCreateRefTerm = "CustomDimensions,CustomMetrics"))
	static void RecordGoogleSocialInteraction(const FString& SocialNetwork, const FString& SocialAction, const FString& SocialTarget, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics);

	UFUNCTION(BlueprintCallable, Category = "Google Analytics", meta = (AutoCreateRefTerm = "CustomDimensions,CustomMetrics"))
	static void RecordGoogleUserTiming(const FString& TimingCategory, const int32 TimingValue, const FString& TimingName, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics);

	UFUNCTION(BlueprintCallable, Category = "Google Analytics")
	static void SetTrackingId(const FString& TrackingId);

	UFUNCTION(BlueprintPure, Category = "Google Analytics")
	static FString GetTrackingId();

	UFUNCTION(BlueprintCallable, Category = "Google Analytics")
	static void SetAnonymizeIP(const bool Anonymize);
};