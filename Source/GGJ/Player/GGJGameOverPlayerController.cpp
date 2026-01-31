// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/GGJGameOverPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraActor.h"
#include "Game/GGJGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/GGJGameOverWidget.h"

void AGGJGameOverPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (GameOverWidgetClass)
	{
		GameOverWidget = CreateWidget<UGGJGameOverWidget>(this, GameOverWidgetClass);
		if (GameOverWidget)
		{
			GameOverWidget->AddToViewport(0);
			UGGJGameInstance* GI = GetGameInstance<UGGJGameInstance>();
			if (GI)
			{
				GameOverWidget->SetScore(GI->Score);
			}
			
			FInputModeGameAndUI Mode;
			Mode.SetWidgetToFocus(GameOverWidget->TakeWidget());
			Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			SetInputMode(Mode);

			bShowMouseCursor = false;
		}
	}
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (LocalPlayer)
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (GameOverInputMappingContext)
			{
				// InputSubsystem->RemoveMappingContext(GameOverInputMappingContext);
				InputSubsystem->AddMappingContext(GameOverInputMappingContext, 0);
			}
		}
	}
}

void AGGJGameOverPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	TArray<AActor*> FoundCameras;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(), FName("MainCamera"), FoundCameras);

	if (!FoundCameras.IsEmpty())
	{
		SetViewTarget(FoundCameras[0]);
	}
}

void AGGJGameOverPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(ToTitleAction, ETriggerEvent::Started, this, &AGGJGameOverPlayerController::ToTitle);
		
	}

}

void AGGJGameOverPlayerController::ToTitle()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("Lobby")));

}
