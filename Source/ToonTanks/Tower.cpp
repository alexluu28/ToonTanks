// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void ATower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (InFireRange())
	{
		//if in range, rotate tower turret toward tank
		RotateTurret(Tank->GetActorLocation());
	}
}

void ATower::HandleDestruction()
{
	Super::HandleDestruction();
	Destroy();

	// ALWAYS check if the cast was successful before using the casted pointer
	if (Tank)
	{
		// If the cast succeeded, we can now call ATankPawn-specific functions
		Tank->AddXP(100); // Call the AddXP function on the TankPawn instance
		UE_LOG(LogTemp, Log, TEXT("EnemyTurret: Gave 100 XP to TankPawn."));
	}
	else
	{
		// The player pawn was not an ATankPawn, or PlayerPawn was nullptr
		UE_LOG(LogTemp, Warning, TEXT("EnemyTurret: Could not find or cast player pawn to ATankPawn."));
	}
}

void ATower::BeginPlay()
{
	Super::BeginPlay();

	//casting to ATank this is where the player will spawn (ala the tank)
	Tank = Cast<ATank>(UGameplayStatics::GetPlayerPawn(this, 0));

	//created a timer that called Fire(CheckFireCondition) every 2 secs
	GetWorldTimerManager().SetTimer(
		FireRateTimerHandle,
		this,
		&ATower::CheckFireCondition,
		FireRate,
		true);
}

void ATower::CheckFireCondition()
{
	if (Tank == nullptr)
	{
		return;
	}
	//checks if tank is in range and alive
	if (InFireRange() && Tank->bAlive)
	{
		Fire();
	}
}
//check if the tank is in fire range of the tower
bool ATower::InFireRange()
{
	if (Tank)
	{
		float Distance = FVector::Dist(GetActorLocation(), Tank->GetActorLocation());
		if (Distance <= FireRange)
		{
			return true;
		}
	}
	return false;
}

