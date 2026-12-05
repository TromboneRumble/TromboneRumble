// Copyright (C) 2026 biksari studio. All Rights Reserved.

#include "UI/UserWidgets/Settings/VideoOptionPanel.h"
#include "Components/VerticalBox.h"
#include "GameFramework/GameUserSettings.h"
#include "SaveData/TromboneSaveGame.h"
#include "Subsystems/SaveManagerSubsystem.h"
#include "RHI.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UI/UserWidgets/Settings/SubWidgets/OptionCycleRowWidget.h"

namespace
{
	// "1920x1080" or "1920 x 1080". Zero when the label is not a resolution
	FIntPoint ParseResolutionLabel(const FText& Label)
	{
		FString Left, Right;
		if (Label.ToString().Replace(TEXT(" "), TEXT("")).Split(TEXT("x"), &Left, &Right))
		{
			return FIntPoint(FCString::Atoi(*Left), FCString::Atoi(*Right));
		}
		return FIntPoint::ZeroValue;
	}

	int32 FindResolutionLabel(const TArray<FText>& Labels, const FIntPoint& Resolution)
	{
		return Labels.IndexOfByPredicate([&Resolution](const FText& Label) { return ParseResolutionLabel(Label) == Resolution; });
	}

	// Resolution of the selected label. Zero when nothing is selected or the label is not a resolution
	FIntPoint GetSelectedResolution(const UOptionCycleRowWidget& Row)
	{
		const TArray<FText>& Options = Row.GetOptions();
		const int32 Index = Row.GetCurrentIndex();
		return Options.IsValidIndex(Index) ? ParseResolutionLabel(Options[Index]) : FIntPoint::ZeroValue;
	}

	// The quality rows, the GameUserSettings getter each one shows and the field each one applies to
	struct FQualityOption
	{
		EGraphicsOptionType Type;
		int32 (UGameUserSettings::*Get)() const;
		int32 FGraphicsSettingData::*Field;
	};

	const FQualityOption QualityOptions[] =
	{
		{ EGraphicsOptionType::ViewDistance,       &UGameUserSettings::GetViewDistanceQuality,       &FGraphicsSettingData::ViewDistance },
		{ EGraphicsOptionType::AntiAliasing,       &UGameUserSettings::GetAntiAliasingQuality,       &FGraphicsSettingData::AntiAliasing },
		{ EGraphicsOptionType::PostProcess,        &UGameUserSettings::GetPostProcessingQuality,     &FGraphicsSettingData::PostProcess },
		{ EGraphicsOptionType::Shadow,             &UGameUserSettings::GetShadowQuality,             &FGraphicsSettingData::Shadow },
		{ EGraphicsOptionType::GlobalIllumination, &UGameUserSettings::GetGlobalIlluminationQuality, &FGraphicsSettingData::GlobalIllumination },
		{ EGraphicsOptionType::Reflections,        &UGameUserSettings::GetReflectionQuality,         &FGraphicsSettingData::Reflections },
		{ EGraphicsOptionType::Texture,            &UGameUserSettings::GetTextureQuality,            &FGraphicsSettingData::Texture },
		{ EGraphicsOptionType::Effects,            &UGameUserSettings::GetVisualEffectQuality,       &FGraphicsSettingData::Effects },
	};
}

UWidget* UVideoOptionPanel::GetFirstFocusRow() const
{
	// Rows are built dynamically from the data table; use container order for a stable first focus
	if (VB_OptionContainer && VB_OptionContainer->GetChildrenCount() > 0)
	{
		if (const UOptionCycleRowWidget* FirstRow = Cast<UOptionCycleRowWidget>(VB_OptionContainer->GetChildAt(0)))
		{
			return FirstRow->GetFocusWidget();
		}
	}
	return nullptr;
}

void UVideoOptionPanel::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	BuildOptions();
}

void UVideoOptionPanel::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	// At runtime UOptionPanelBase::NativeConstruct calls RefreshUI
	if (IsDesignTime())
	{
		BuildOptions();
		RefreshUI();
	}
}

void UVideoOptionPanel::RefreshUI()
{
	Super::RefreshUI();
	
	if (!GEngine)
	{
		return;
	}
	
    const UGameUserSettings* VideoSettings = GEngine->GetGameUserSettings();
    if (!VideoSettings || CreatedWidgets.Num() == 0)
    {
    	return;
    }

	if (UOptionCycleRowWidget* OverallRow = CreatedWidgets.FindRef(EGraphicsOptionType::OverallQuality))
	{
		const int32 OverallLevel = VideoSettings->GetOverallScalabilityLevel();
		const int32 CustomIndex = OverallRow->GetOptions().Num() - 1;
		OverallRow->SetSelectedIndex(OverallLevel == -1 ? CustomIndex : OverallLevel);
	}

	for (const FQualityOption& Option : QualityOptions)
	{
		if (UOptionCycleRowWidget* Row = CreatedWidgets.FindRef(Option.Type))
		{
			Row->SetSelectedIndex((VideoSettings->*Option.Get)());
		}
	}

	if (UOptionCycleRowWidget* ResWidget = CreatedWidgets.FindRef(EGraphicsOptionType::Resolution))
	{
		const FIntPoint CurrentRes = VideoSettings->GetScreenResolution();

		// A window can be any size, and the engine stores the size of a resized window as the resolution.
		// The row has to show that size, or it shows another one, the panel counts as changed, and applying writes that one
		TArray<FText> ResOptions = BaseResolutionOptions;
		if (CurrentRes.X > 0 && CurrentRes.Y > 0 && FindResolutionLabel(ResOptions, CurrentRes) == INDEX_NONE)
		{
			ResOptions.Add(FText::FromString(FString::Printf(TEXT("%dx%d"), CurrentRes.X, CurrentRes.Y)));
			ResOptions.Sort([](const FText& A, const FText& B)
			{
				const FIntPoint ResA = ParseResolutionLabel(A);
				const FIntPoint ResB = ParseResolutionLabel(B);
				return ResA.X != ResB.X ? ResA.X < ResB.X : ResA.Y < ResB.Y;
			});
		}

		// Rebuilding the rotator resets its selection, so only when the labels changed
		const TArray<FText>& ShownOptions = ResWidget->GetOptions();
		bool bOptionsChanged = ShownOptions.Num() != ResOptions.Num();
		for (int32 i = 0; !bOptionsChanged && i < ResOptions.Num(); ++i)
		{
			bOptionsChanged = !ShownOptions[i].EqualTo(ResOptions[i]);
		}
		if (bOptionsChanged)
		{
			ResWidget->SetOptions(ResOptions);
		}

		const int32 TargetIdx = FindResolutionLabel(ResOptions, CurrentRes);
		ResWidget->SetSelectedIndex(TargetIdx != INDEX_NONE ? TargetIdx : 0);
	}
	
	if (UOptionCycleRowWidget* VSyncRow = CreatedWidgets.FindRef(EGraphicsOptionType::VSync))
	{
		VSyncRow->SetSelectedIndex(VideoSettings->IsVSyncEnabled() ? 1 : 0);
	}

	if (UOptionCycleRowWidget* WindowModeRow = CreatedWidgets.FindRef(EGraphicsOptionType::WindowMode))
	{
		// The row lists the modes in EWindowMode order
		const int32 WindowModeIndex = VideoSettings->GetFullscreenMode();
		WindowModeRow->SetSelectedIndex(WindowModeIndex);
		OnWindowModeChanged(WindowModeIndex, ERotatorDirection::Right);
	}
}

void UVideoOptionPanel::ApplySettingsFromUI(bool bSaveToDisk)
{
	Super::ApplySettingsFromUI(bSaveToDisk);
	
	if (!SaveManagerSubsystem)
	{
	    return;
	}

    FGraphicsSettingData NewSettings;

	if (const UOptionCycleRowWidget* OverallRow = CreatedWidgets.FindRef(EGraphicsOptionType::OverallQuality))
	{
		NewSettings.OverallQuality = OverallRow->GetCurrentIndex();
	}

	for (const FQualityOption& Option : QualityOptions)
	{
		if (const UOptionCycleRowWidget* Row = CreatedWidgets.FindRef(Option.Type))
		{
			NewSettings.*Option.Field = Row->GetCurrentIndex();
		}
	}

	if (const UOptionCycleRowWidget* ResRow = CreatedWidgets.FindRef(EGraphicsOptionType::Resolution))
	{
		const FIntPoint Resolution = GetSelectedResolution(*ResRow);
		if (Resolution != FIntPoint::ZeroValue)
		{
			NewSettings.Resolution = Resolution;
		}
	}

	if (const UOptionCycleRowWidget* VSyncRow = CreatedWidgets.FindRef(EGraphicsOptionType::VSync))
	{
		NewSettings.bVSync = VSyncRow->GetCurrentIndex() == 1;
	}

	if (const UOptionCycleRowWidget* WindowModeRow = CreatedWidgets.FindRef(EGraphicsOptionType::WindowMode))
	{
		NewSettings.WindowMode = EWindowMode::ConvertIntToWindowMode(WindowModeRow->GetCurrentIndex());
	}

	SaveManagerSubsystem->ApplyVideo(NewSettings, bSaveToDisk);
}

bool UVideoOptionPanel::IsDirty() const
{
    if (Super::IsDirty())
    {
    	return true;
    }

    if (!GEngine)
    {
    	return false;
    }
	
    UGameUserSettings* VideoSettings = GEngine->GetGameUserSettings();
    if (!VideoSettings || CreatedWidgets.Num() == 0)
    {
    	return false;
    }

	for (const FQualityOption& Option : QualityOptions)
	{
		const UOptionCycleRowWidget* Row = CreatedWidgets.FindRef(Option.Type);
		if (Row && Row->GetCurrentIndex() != (VideoSettings->*Option.Get)()) return true;
	}

	if (const UOptionCycleRowWidget* VSyncRow = CreatedWidgets.FindRef(EGraphicsOptionType::VSync))
	{
		if ((VSyncRow->GetCurrentIndex() == 1) != VideoSettings->IsVSyncEnabled()) return true;
	}

	if (const UOptionCycleRowWidget* WindowModeRow = CreatedWidgets.FindRef(EGraphicsOptionType::WindowMode))
	{
		if (EWindowMode::ConvertIntToWindowMode(WindowModeRow->GetCurrentIndex()) != VideoSettings->GetFullscreenMode()) return true;
	}

	if (const UOptionCycleRowWidget* ResRow = CreatedWidgets.FindRef(EGraphicsOptionType::Resolution))
	{
		const FIntPoint Resolution = GetSelectedResolution(*ResRow);
		if (Resolution != FIntPoint::ZeroValue && Resolution != VideoSettings->GetScreenResolution()) return true;
	}

	return false;
}

void UVideoOptionPanel::BuildOptions()
{
	if (!GraphicsOptionsDataTable || !OptionCycleWidgetClass || !VB_OptionContainer) return;

	VB_OptionContainer->ClearChildren();
	CreatedWidgets.Empty();

	static const FString ContextString(TEXT("Graphics Option Context"));
	TArray<FGraphicsOptionRow*> AllRows;
	GraphicsOptionsDataTable->GetAllRows<FGraphicsOptionRow>(ContextString, AllRows);

	for (const FGraphicsOptionRow* Row : AllRows)
	{
		if (!Row) continue;

		if (UOptionCycleRowWidget* NewWidget = CreateWidget<UOptionCycleRowWidget>(this, OptionCycleWidgetClass))
		{
			TArray<FText> Labels = Row->OptionLabels;
			const int32 StartIndex = Row->DefaultIndex;

			if (Row->OptionType == EGraphicsOptionType::Resolution)
			{
				TArray<FIntPoint> SupportedResolutions;
				if (UKismetSystemLibrary::GetSupportedFullscreenResolutions(SupportedResolutions))
				{
					Labels.RemoveAll([&SupportedResolutions](const FText& Label) { return !SupportedResolutions.Contains(ParseResolutionLabel(Label)); });
				}
				BaseResolutionOptions = Labels;
			}

			NewWidget->ForceInit(Row->DisplayName, Labels, StartIndex);
			VB_OptionContainer->AddChild(NewWidget);
			
			CreatedWidgets.Add(Row->OptionType, NewWidget);
			
			if (Row->OptionType == EGraphicsOptionType::OverallQuality)
			{
				NewWidget->OnRotatedWithDirection().AddDynamic(this, &UVideoOptionPanel::OnOverallQualityChanged);
			}
			else if (Row->OptionType == EGraphicsOptionType::WindowMode)
			{
				NewWidget->OnRotatedWithDirection().AddDynamic(this, &UVideoOptionPanel::OnWindowModeChanged);
			}
			else if (Row->OptionType == EGraphicsOptionType::Resolution || Row->OptionType == EGraphicsOptionType::VSync)
			{
				NewWidget->OnRotatedWithDirection().AddDynamic(this, &UVideoOptionPanel::OnResolutionOrVSyncChanged);
			}
			else
			{
				NewWidget->OnRotatedWithDirection().AddDynamic(this, &UVideoOptionPanel::OnSubOptionChanged);
			}
		}
	}
}

void UVideoOptionPanel::OnOverallQualityChanged(const int32 Value, ERotatorDirection RotatorDir)
{
	const int32 CustomIndex = CreatedWidgets[EGraphicsOptionType::OverallQuality]->GetOptions().Num() - 1;
	if (Value == CustomIndex) return;

	for (const FQualityOption& Option : QualityOptions)
	{
		if (UOptionCycleRowWidget* Row = CreatedWidgets.FindRef(Option.Type))
		{
			Row->SetSelectedIndex(Value);
		}
	}
	
	OnSettingsChanged.Broadcast();
}

void UVideoOptionPanel::OnSubOptionChanged(int32 Value, ERotatorDirection RotatorDir)
{
	if (UOptionCycleRowWidget* OverallRow = CreatedWidgets.FindRef(EGraphicsOptionType::OverallQuality))
	{
		OverallRow->SetSelectedIndex(OverallRow->GetOptions().Num() - 1);
	}
	
	OnSettingsChanged.Broadcast();
}

void UVideoOptionPanel::OnWindowModeChanged(const int32 Value, ERotatorDirection RotatorDir)
{
	if (UOptionCycleRowWidget* ResWidget = CreatedWidgets.FindRef(EGraphicsOptionType::Resolution))
	{
		ResWidget->SetInteractionEnabled(EWindowMode::ConvertIntToWindowMode(Value) == EWindowMode::Windowed);
	}
	
	OnSettingsChanged.Broadcast();
}

void UVideoOptionPanel::OnResolutionOrVSyncChanged(int32 Value, ERotatorDirection RotatorDir)
{
	OnSettingsChanged.Broadcast();
}
