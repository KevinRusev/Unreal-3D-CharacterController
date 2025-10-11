// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomCharacterController.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

// Sets default values
ACustomCharacterController::ACustomCharacterController()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create Camera Boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create Follow Camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Configure Character Movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = JumpHeight;
	GetCharacterMovement()->AirControl = 0.2f;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	// Don't rotate when the controller rotates
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}

// Called when the game starts or when spawned
void ACustomCharacterController::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACustomCharacterController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Check for nearby interactables
	CheckForInteractables();
}

// Called to bind functionality to input
void ACustomCharacterController::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Movement Bindings
	PlayerInputComponent->BindAxis("MoveForward", this, &ACustomCharacterController::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ACustomCharacterController::MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &ACustomCharacterController::Turn);
	PlayerInputComponent->BindAxis("LookUp", this, &ACustomCharacterController::LookUp);

	// Action Bindings
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACustomCharacterController::Jump);
	PlayerInputComponent->BindAction("Run", IE_Pressed, this, &ACustomCharacterController::StartRunning);
	PlayerInputComponent->BindAction("Run", IE_Released, this, &ACustomCharacterController::StopRunning);
	PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &ACustomCharacterController::StartCrouching);
	PlayerInputComponent->BindAction("Crouch", IE_Released, this, &ACustomCharacterController::StopCrouching);
	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &ACustomCharacterController::Interact);
}

// Movement Functions
void ACustomCharacterController::MoveForward(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		// Find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// Get forward direction
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void ACustomCharacterController::MoveRight(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		// Find out which way is right
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// Get right direction
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void ACustomCharacterController::Turn(float Value)
{
	if (Value != 0.0f)
	{
		AddControllerYawInput(Value * MouseSensitivity);
	}
}

void ACustomCharacterController::LookUp(float Value)
{
	if (Value != 0.0f)
	{
		AddControllerPitchInput(Value * MouseSensitivity);
	}
}

void ACustomCharacterController::StartRunning()
{
	bIsRunning = true;
	SetMovementSpeed(RunSpeed);
}

void ACustomCharacterController::StopRunning()
{
	bIsRunning = false;
	if (!bIsCrouching)
	{
		SetMovementSpeed(WalkSpeed);
	}
}

void ACustomCharacterController::StartCrouching()
{
	bIsCrouching = true;
	GetCharacterMovement()->bWantsToCrouch = true;
	SetMovementSpeed(CrouchSpeed);
}

void ACustomCharacterController::StopCrouching()
{
	bIsCrouching = false;
	GetCharacterMovement()->bWantsToCrouch = false;
	if (bIsRunning)
	{
		SetMovementSpeed(RunSpeed);
	}
	else
	{
		SetMovementSpeed(WalkSpeed);
	}
}

void ACustomCharacterController::Jump()
{
	Super::Jump();
	GetCharacterMovement()->JumpZVelocity = JumpHeight;
}

// Interaction System
void ACustomCharacterController::Interact()
{
	if (CurrentInteractable)
	{
		// For now, just print debug message
		// In a full game, you'd call an interface method on the interactable
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, 
				FString::Printf(TEXT("Interacting with: %s"), *CurrentInteractable->GetName()));
		}
	}
}

void ACustomCharacterController::CheckForInteractables()
{
	// Perform line trace to find interactable objects
	FVector Start = GetActorLocation();
	FVector End = Start + (GetActorForwardVector() * InteractionDistance);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		Start,
		End,
		ECollisionChannel::ECC_Visibility,
		QueryParams
	);

	if (bHit && HitResult.GetActor())
	{
		// Check if the hit actor has an "Interactable" tag
		if (HitResult.GetActor()->Tags.Contains("Interactable"))
		{
			if (CurrentInteractable != HitResult.GetActor())
			{
				CurrentInteractable = HitResult.GetActor();
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 0.1f, FColor::Yellow, 
						FString::Printf(TEXT("Can interact with: %s"), *CurrentInteractable->GetName()));
				}
			}
		}
		else
		{
			CurrentInteractable = nullptr;
		}
	}
	else
	{
		CurrentInteractable = nullptr;
	}

	// Debug line (remove in final version)
	#if WITH_EDITOR
	DrawDebugLine(GetWorld(), Start, End, CurrentInteractable ? FColor::Green : FColor::Red, false, 0.1f);
	#endif
}

// Utility Functions
void ACustomCharacterController::SetMovementSpeed(float NewSpeed)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = NewSpeed;
	}
}

