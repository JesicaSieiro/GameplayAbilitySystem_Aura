// Copyright Mechanics.


#include "EnhancedInputSubsystems.h"
#include "Player/AuraPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Interaction/EnemyInterface.h"

AAuraPlayerController::AAuraPlayerController()
{
	bReplicates = true;
}

void AAuraPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	CursorTrace();
}

void AAuraPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(AuraContext);

	UEnhancedInputLocalPlayerSubsystem* Subsytem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	check(Subsytem);

	Subsytem->AddMappingContext(AuraContext, 0);
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;

	//INPUT----------------------------
	/*
	 * modos de input" que  permite interactuar tanto con el juego como con la UI al mismo tiempo.
	 * 1- el cursor no quedará atrapado dentro de la ventana del juego
	 * 2-  el cursor permanecerá visible incluso durante la captura  (por ejemplo, al hacer clic y arrastrar la cámara)
	 * 
	*/
	FInputModeGameAndUI InputModeData;
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputModeData.SetHideCursorDuringCapture(false);
	SetInputMode(InputModeData);
}

void AAuraPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent=CastChecked<UEnhancedInputComponent>(InputComponent);
	EnhancedInputComponent->BindAction(MoveAction,ETriggerEvent::Triggered,this,&AAuraPlayerController::Move);
}
/*
 * cada vez que se pulse WASD moveaction rellenara los datos segun como fue configurado el contexto
 * la fn mive necesita aceptar esos datos en forma e un calor de accion de entrada
 */
void AAuraPlayerController::Move(const struct FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector =InputActionValue.Get<FVector2D>();
	const FRotator Rotation = GetControlRotation();
	//giro horizontal
	const FRotator YawRotation (0.f,Rotation.Yaw,0.f);
/*
	ForwardDirection -> el eje X  = "hacia adelante" relativo a la camara.
	RightDirection -> el eje Y  = "hacia la derecha" relativo a la camara.
 */
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = Cast<APawn>(GetPawn()))
	{
		/*
		 * AddMovementInput no mueve al pawn directamente; acumula
		 * un vector de movimiento que el MovementComponent del personaje procesará ese frame
		 * (aplicando velocidad, aceleración, colisiones, etc.).
		 */
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisVector.X);
	}
	
}

void AAuraPlayerController::CursorTrace()
{
	FHitResult CursorHit;
	GetHitResultUnderCursor(ECC_Visibility,false,CursorHit);
	if (!CursorHit.bBlockingHit)return;
	LastActor=ThisActor;
	ThisActor=CursorHit.GetActor();
	/*
	 * Line trace from cursor there are several scenarios:
	 * A. LastActor is null and ThisActor is null
	 *		- do nothing (is not an enemy)
	 * B. LastActor is null and ThisActor is valid
	 *		- Highlight ThisActor
	 * C. LastActor is valid and ThisActor is null
	 *		- UnHighlight ThisActor
	 * D. Both actors are valid, but LastActor!=ThisActor
	 *		-  UnHighlight LastActor and Highlight ThisActor
	 * E. Both actors are valid and are the same actor
	 *		- do nothing 
	 */

	if (LastActor==nullptr)
	{
		//Case B
		if (ThisActor!=nullptr)
			ThisActor->HighlightActor();
		// else -> case A (both are null) -> do nothing
	}
	else // LastActor is valid
	{
		if (ThisActor==nullptr)
		{
			// Case c
			LastActor->UnHighlightActor();
		}else
		{
			if (ThisActor!=LastActor)
			{
				//case D
				LastActor->UnHighlightActor();
				ThisActor->HighlightActor();
			}
			// else-> case E (are the same actor) -> do nothing
		}
	}	
}
	