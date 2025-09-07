// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"

#include "ToonTanksGameMode.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;

	//DamageTaken is bound to OnTakeAnyDamage delegate
	//takes the owner of the health component, when it takes any damage-calls the damage taken function
	GetOwner()->OnTakeAnyDamage.AddDynamic(this,&UHealthComponent::DamageTaken);

	//gamemode is constructed
	ToonTanksGameMode = Cast<AToonTanksGameMode>(UGameplayStatics::GetGameMode(this));
}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthComponent::DamageTaken(AActor* DamagedActor,float Damage,const UDamageType* DamageType,class AController* Instigator,AActor* DamageCauser)
{
	if (Damage<=0.f) return;
	//decrement health on damage taken
	CurrentHealth = Health -= Damage;
	UE_LOG(LogTemp, Warning, TEXT("%p CurrentHealth: %f"), DamagedActor,CurrentHealth);
	if (Health<-0.f && ToonTanksGameMode)
	{
		ToonTanksGameMode->ActorDied(DamagedActor);
		UE_LOG(LogTemp, Warning, TEXT("%p HAS DIED"), DamagedActor);

	}
}
float UHealthComponent::GetCurrentHealth() const
{
	return CurrentHealth;
}
float UHealthComponent::GetMaxHealth() const
{
	return MaxHealth;
}

