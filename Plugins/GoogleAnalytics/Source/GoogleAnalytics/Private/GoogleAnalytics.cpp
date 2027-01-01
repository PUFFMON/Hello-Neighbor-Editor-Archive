#include "GoogleAnalyticsBlueprintLibrary.h"
#include "Modules/ModuleManager.h"
#include "Interfaces/IAnalyticsProviderModule.h"
#include "Interfaces/IAnalyticsProvider.h"

/** Stands in for the analytics provider that DefaultEngine.ini names. It gives the engine no provider, so nothing is recorded or sent. */
class FAnalyticsGoogleAnalytics : public IAnalyticsProviderModule
{
public:
	virtual TSharedPtr<IAnalyticsProvider> CreateAnalyticsProvider(const FAnalyticsProviderConfigurationDelegate& GetConfigValue) const override
	{
		return nullptr;
	}
};

IMPLEMENT_MODULE(FAnalyticsGoogleAnalytics, GoogleAnalytics)

void UGoogleAnalyticsBlueprintLibrary::RecordGoogleScreen(const FString& ScreenName, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics) {}
void UGoogleAnalyticsBlueprintLibrary::RecordGoogleEvent(const FString& EventCategory, const FString& EventAction, const FString& EventLabel, const int32 EventValue, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics) {}
void UGoogleAnalyticsBlueprintLibrary::RecordGoogleEvent(const FString& EventCategory, const FString& EventAction, const FString& EventLabel, const int32 EventValue) {}
void UGoogleAnalyticsBlueprintLibrary::RecordGoogleSocialInteraction(const FString& SocialNetwork, const FString& SocialAction, const FString& SocialTarget, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics) {}
void UGoogleAnalyticsBlueprintLibrary::RecordGoogleUserTiming(const FString& TimingCategory, const int32 TimingValue, const FString& TimingName, const TArray<FCustomDimension> CustomDimensions, const TArray<FCustomMetric> CustomMetrics) {}
void UGoogleAnalyticsBlueprintLibrary::SetTrackingId(const FString& TrackingId) {}
FString UGoogleAnalyticsBlueprintLibrary::GetTrackingId() { return FString(); }
void UGoogleAnalyticsBlueprintLibrary::SetAnonymizeIP(const bool Anonymize) {}