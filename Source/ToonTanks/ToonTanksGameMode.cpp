// Fill out your copyright notice in the Description page of Project Settings.


#include "ToonTanksGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Tank.h"
#include "ToonTanksPlayerController.h"
#include "Tower.h"
#include "TowerTwo.h"

void AToonTanksGameMode::ActorDied(AActor* DeadActor)
{
	//if the tank is dead
	if (DeadActor==Tank)
	{
		Tank->HandleDestruction();

		if (ToonTanksPlayerController)
		{
			//disables input and takes away mouse cursor upon death
			ToonTanksPlayerController->SetPlayerEnabledState(false);
		}
		GameOver(false);
		//TODO: print visual of number of towers remaining
	}
	else if (ATower* DestroyedTower = Cast<ATower>(DeadActor))
	{
		DestroyedTower->HandleDestruction();
		//subtract one tower from count after its destroyed
		--TargetTowers;
		UE_LOG(LogTemp, Warning, TEXT("New Number of TargetTowers %d"),TargetTowers);

		// Check immediately if all towers are destroyed
		if (TargetTowers == 0)
		{
			GameOver(true); // Game Over (Win)
		}
	}
	else if (ATowerTwo* DestroyedTower2 = Cast<ATowerTwo>(DeadActor))
	{
		DestroyedTower2->HandleDestruction();
		//subtract one tower from count after its destroyed
		--TargetTowers;
		UE_LOG(LogTemp, Warning, TEXT("New Number of TargetTowers %d"),TargetTowers);
		
		// Check immediately if all towers are destroyed
		if (TargetTowers == 0)
		{
			GameOver(true); // Game Over (Win)
		}
	}
}

void AToonTanksGameMode::BeginPlay()
{
	Super::BeginPlay();
	HandleGameStart();
}
//controls the starting of the game
void AToonTanksGameMode::HandleGameStart()
{
	TargetTowers = GetTargetTowerCount() + GetTargetTowerTwoCount();
	UE_LOG(LogTemp, Warning, TEXT("Starting Number of TargetTowers %d"),TargetTowers);
	
	//this is the player 0 controls
	Tank = Cast<ATank>(UGameplayStatics::GetPlayerPawn(this,0));
	ToonTanksPlayerController = Cast<AToonTanksPlayerController>(UGameplayStatics::GetPlayerController(this,0));

	StartGame();
	
	if (ToonTanksPlayerController)
	{
		ToonTanksPlayerController->SetPlayerEnabledState(false);

		FTimerHandle PlayerEnableTimerHandle;

		//enable user input after 3 seconds
		FTimerDelegate PlayerEnableTimerDelegate =  FTimerDelegate::CreateUObject(
			ToonTanksPlayerController,
			&AToonTanksPlayerController::SetPlayerEnabledState,
			true);
		GetWorldTimerManager().SetTimer(PlayerEnableTimerHandle,
			PlayerEnableTimerDelegate,
			StartDelay,
			false);
	}
}

int32 AToonTanksGameMode::GetTargetTowerCount()
{
	TArray<AActor*> Towers;
	//this = world, ATower=returns all the tower class units,Towers=TArray
	UGameplayStatics::GetAllActorsOfClass(this,ATower::StaticClass(),Towers);
	return Towers.Num();
}

int32 AToonTanksGameMode::GetTargetTowerTwoCount()
{
	TArray<AActor*> TowersTwo;
	//this = world, ATower=returns all the tower class units,Towers=TArray
	UGameplayStatics::GetAllActorsOfClass(this,ATowerTwo::StaticClass(),TowersTwo);
	return TowersTwo.Num();
}


