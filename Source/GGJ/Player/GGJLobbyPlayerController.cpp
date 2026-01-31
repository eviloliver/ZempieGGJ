// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/GGJLobbyPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraActor.h"
#include "Game/GGJGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/GGJLobbyMenuWidget.h"

void AGGJLobbyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (LobbyWidgetClass)
	{
		LobbyWidget = CreateWidget<UGGJLobbyMenuWidget>(this, LobbyWidgetClass);
		if (LobbyWidget)
		{
			LobbyWidget->AddToViewport(0);

			LobbyWidget->OnStartGame.AddUObject(this, &AGGJLobbyPlayerController::StartGame);
			LobbyWidget->OnHowToPlay.AddUObject(this, &AGGJLobbyPlayerController::OpenHowTo);
			LobbyWidget->OnQuit.AddUObject(this, &AGGJLobbyPlayerController::QuitGame);

			FInputModeGameAndUI Mode;
			Mode.SetWidgetToFocus(LobbyWidget->TakeWidget());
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
			if (LobbyInputMappingContext)
			{
				// InputSubsystem->RemoveMappingContext(LobbyInputMappingContext);
				InputSubsystem->AddMappingContext(LobbyInputMappingContext, 0);
			}
		}
	}
}

void AGGJLobbyPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	TArray<AActor*> FoundCameras;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(), FName("MainCamera"), FoundCameras);

	if (!FoundCameras.IsEmpty())
	{
		SetViewTarget(FoundCameras[0]);
	}
}

void AGGJLobbyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(MenuUpAction, ETriggerEvent::Started, this, &AGGJLobbyPlayerController::OnMenuUp);
		EnhancedInputComponent->BindAction(MenuDownAction, ETriggerEvent::Started, this, &AGGJLobbyPlayerController::OnMenuDown);
		EnhancedInputComponent->BindAction(MenuConfirmAction, ETriggerEvent::Started, this, &AGGJLobbyPlayerController::OnMenuConfirm);
	}
}

void AGGJLobbyPlayerController::OnMenuUp()
{
	if (bHowToOpen)
	{
		return;
	}
	if (LobbyWidget)
	{
		LobbyWidget->MoveSelection(-1);
	}

}

void AGGJLobbyPlayerController::OnMenuDown()
{
	if (bHowToOpen)
	{
		return;
	}
	if (LobbyWidget)
	{
		LobbyWidget->MoveSelection(+1);
	}
}

void AGGJLobbyPlayerController::OnMenuConfirm()
{
	if (bHowToOpen)
	{
		CloseHowTo();
		return;
	}

	if (LobbyWidget) LobbyWidget->Confirm();
}

void AGGJLobbyPlayerController::StartGame()
{
	if (UGGJGameInstance* GI = GetGameInstance<UGGJGameInstance>())
	{
		GI->StartNewRun(3); 
	}

	UGameplayStatics::OpenLevel(this, FName(TEXT("Level0")));
}

void AGGJLobbyPlayerController::OpenHowTo()
{
	if (bHowToOpen)
	{
		return;
	}
	if (!HowToWidgetClass)
	{
		return;
	}

	if (LobbyWidget)
	{
		LobbyWidget->SetVisibility(ESlateVisibility::Hidden);
	}

	HowToWidget = CreateWidget<UUserWidget>(this, HowToWidgetClass);
	if (!HowToWidget)
	{
		return;
	}

	HowToWidget->AddToViewport(10);
	bHowToOpen = true;
}
void AGGJLobbyPlayerController::CloseHowTo()
{
	if (!bHowToOpen)
	{
		return;
	}

	if (LobbyWidget)
	{
		LobbyWidget->SetVisibility(ESlateVisibility::Visible);
	}

	if (HowToWidget)
	{
		HowToWidget->RemoveFromParent();
		HowToWidget = nullptr;
	}
	bHowToOpen = false;
}

void AGGJLobbyPlayerController::QuitGame()
{
	UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);

}
