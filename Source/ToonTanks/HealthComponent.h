// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TOONTANKS_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

	// Getter for Current Health.
	// UFUNCTION(BlueprintPure) makes it available in Blueprints as a pure function.
	UFUNCTION(BlueprintPure, Category = "Health")
	float GetCurrentHealth() const;

	// Getter for Current Health.
	// UFUNCTION(BlueprintPure) makes it available in Blueprints as a pure function.
	UFUNCTION(BlueprintPure, Category = "Health")
	float GetMaxHealth() const;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;


private:
	UPROPERTY(EditAnywhere)
	float MaxHealth = 100.f;
	
	float Health = 0.f;

	float CurrentHealth;
	
	UFUNCTION()
	void DamageTaken(
		//actor taking the damage
		AActor* DamagedActor,

		//damage amount
		float Damage,

		//type of damage i.e. fire damage
		const UDamageType* DamageType,

		//the controller possessing the pawn that did the damage
		class AController* Instigator,

		//who caused the damage i.e. projectile itself
		AActor* DamageCauser);

	class AToonTanksGameMode* ToonTanksGameMode;
	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
