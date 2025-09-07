// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

//constructor
ATank::ATank()
{
	//construct a spring arm component and attach spring arm to the root component
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(RootComponent);
	
	//construct a camera component and attach to spring arm
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	// Set this pawn to call Tick() every frame. You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Initialize level-up system variables
	CurrentXP = 0;
	CurrentLevel = 1;

	// Initialize the XPRequiredForLevel array with default values.
	// These values can be overridden in the Blueprint editor for instances of this class.
	XPRequiredForLevel.Add(0);     // Level 1 (start)
	XPRequiredForLevel.Add(100);   // Level 2 (requires 100 total XP)
	XPRequiredForLevel.Add(300);   // Level 3 (requires 300 total XP)
	XPRequiredForLevel.Add(600);   // Level 4 (requires 600 total XP)
	XPRequiredForLevel.Add(1000);  // Level 5 (requires 1000 total XP)
	XPRequiredForLevel.Add(1500);  // Level 6
	XPRequiredForLevel.Add(2100);  // Level 7
	XPRequiredForLevel.Add(2800);  // Level 8
	XPRequiredForLevel.Add(3600);  // Level 9
	XPRequiredForLevel.Add(4500);  // Level 10
	// Add more levels as needed
}


void ATank::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	//this handles WASD movement
	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ATank::Move);
	//bounds axis mapping
	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ATank::Turn);
	//to fire a projectile
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ATank::Fire);
}

void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	//rotates turret every tick
	if (TankPlayerController)
	{
		//data from the line trace
		FHitResult HitResult;
		TankPlayerController->GetHitResultUnderCursor(
			ECollisionChannel::ECC_Visibility,
			false,
			HitResult);
		//rotates turret at impact point
		RotateTurret(HitResult.ImpactPoint);

	}
}

void ATank::HandleDestruction()
{
	Super::HandleDestruction();
	SetActorHiddenInGame(true);
	SetActorTickEnabled(false);
	bAlive = false;
}

void ATank::BeginPlay()
{
	Super::BeginPlay();

	//gain access to the controller with GetController()
	//through casting changing GetController value return(AController) to APlayerController type
	//cast from AController* to APlayerController* so we can access APlayerController::GetHitResultUnderCursor
	TankPlayerController = Cast<APlayerController>(GetController());
}



void ATank::Move(float Value)
{
	FVector DeltaLocation = FVector::ZeroVector;
	
	// X = Value * Speed * DeltaTime
	//DeltaTime makes it framerate independent for smoother movement
	DeltaLocation.X = Value * Speed * UGameplayStatics::GetWorldDeltaSeconds(this);
	
	//moves actor by an offset
	AddActorLocalOffset(DeltaLocation, true);
}

//turn function
void ATank::Turn(float Value)
{
	//zeroed out
	FRotator DeltaRotation = FRotator::ZeroRotator;
	
	//Yaw = Value * TurnRate * DeltaTime
	DeltaRotation.Yaw = Value * TurnRate * UGameplayStatics::GetWorldDeltaSeconds(this);
	AddActorLocalRotation(DeltaRotation, true);
}


int32 ATank::GetMaxLevel() const
{
	return XPRequiredForLevel.Num(); // The number of elements in the array corresponds to the max level
}

int32 ATank::GetXPForLevel(int32 Level) const
{
	if (Level <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("GetXPForLevel: Level must be 1 or greater. Returning 0."));
		return 0;
	}
	if (Level > XPRequiredForLevel.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("GetXPForLevel: Level %d is beyond the defined max level (%d). Returning XP for max level."), Level, XPRequiredForLevel.Num());
		return XPRequiredForLevel.Last(); // Return XP for the highest defined level
	}

	// Levels are 1-indexed, TArray is 0-indexed
	return XPRequiredForLevel[Level - 1];
}

void ATank::AddXP(int32 Amount)
{
	if (Amount <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("AddXP: Amount must be positive. No XP added."));
		return;
	}

	CurrentXP += Amount;
	UE_LOG(LogTemp, Log, TEXT("XP Gained: %d. Current XP: %d"), Amount, CurrentXP);

	// Check for level up
	while (CurrentLevel < GetMaxLevel() && CurrentXP >= GetXPForLevel(CurrentLevel + 1))
	{
		CurrentLevel++;
		UE_LOG(LogTemp, Log, TEXT("Tank Leveled Up! New Level: %d"), CurrentLevel);

		// Call the BlueprintImplementableEvent to handle level-up logic in Blueprint
		OnLevelUp(CurrentLevel);

		// If you want to carry over excess XP, you can subtract the XP needed for the just-reached level.
		// CurrentXP -= GetXPForLevel(CurrentLevel); // This would reset XP to 0 at the start of the new level
		// Or, if you want to keep it cumulative, the check `CurrentXP >= GetXPForLevel(CurrentLevel + 1)` handles it.
		// The current implementation allows excess XP to count towards the *next* level.
	}
}
