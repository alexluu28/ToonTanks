// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Tank.generated.h"

/**
 * 
 */
UCLASS()
class TOONTANKS_API ATank : public ABasePawn
{
	GENERATED_BODY()

public:
	//constructor
	ATank();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//destruction
	void HandleDestruction();

	//public getter function
	APlayerController* GetTankPlayerController() const{return TankPlayerController;}

	//checks if tank is alive
	bool bAlive = true;

	// --- Level Up System Properties ---
	/**
	 * @brief An array representing the CUMULATIVE experience points required to reach the START of each subsequent level.
	 * Index 0: XP for Level 1 (0 XP, as you start at Level 1).
	 * Index 1: XP needed to reach Level 2.
	 * Index 2: XP needed to reach Level 3, and so on.
	 * This can be set directly in the Blueprint defaults of this class.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Leveling")
	TArray<int32> XPRequiredForLevel;

	/**
 * @brief The player's current accumulated experience points.
 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Leveling")
	int32 CurrentXP;

	/**
	 * @brief The player's current level.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Leveling")
	int32 CurrentLevel;

	// --- Level Up System Functions ---

	/**
	 * @brief Adds experience points to the tank and checks for level-ups.
	 * @param Amount The amount of XP to add.
	 */
	UFUNCTION(BlueprintCallable, Category = "Leveling")
	void AddXP(int32 Amount);
	
	/**
	 * @brief Returns the total XP required to reach the specified level.
	 * Levels are 1-indexed. Returns the last defined XP if level is too high.
	 * @param Level The target level (1-indexed).
	 * @return The cumulative XP required for that level.
	 */
	UFUNCTION(BlueprintPure, Category = "Leveling")
	int32 GetXPForLevel(int32 Level) const;

	/**
	 * @brief Calculates and returns the maximum level defined in the XP array.
	 * @return The maximum achievable level.
	 */
	UFUNCTION(BlueprintPure, Category = "Leveling")
	int32 GetMaxLevel() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	/**
 * @brief Internal function to handle the level-up process (e.g., increase stats, play effects).
 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Leveling")
	void OnLevelUp(int32 NewLevel); // BlueprintImplementableEvent allows you to implement this in Blueprint

private:
	//components
	//these are pointers that forward declared with CLASS
	UPROPERTY(VisibleAnywhere, Category="Components")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, Category="Components")
	class UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, Category="Movement")
	float Speed = 200.f;

	UPROPERTY(EditAnywhere, Category="Movement")
	float TurnRate = 45.f;

	void Move(float Value);
	void Turn(float Value);

	APlayerController* TankPlayerController;
};
