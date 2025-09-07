// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthTwoComponent.h"
#include "ToonTanksGameMode.h"
#include "Kismet/GameplayStatics.h"
// Sets default values for this component's properties
UHealthTwoComponent::UHealthTwoComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthTwoComponent::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;

	//DamageTaken is bound to OnTakeAnyDamage delegate
	//takes the owner of the health component, when it takes any damage-calls the damage taken function
	GetOwner()->OnTakeAnyDamage.AddDynamic(this,&UHealthTwoComponent::DamageTaken);

	//gamemode is constructed
	ToonTanksGameMode = Cast<AToonTanksGameMode>(UGameplayStatics::GetGameMode(this));
	
}


// Called every frame
void UHealthTwoComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthTwoComponent::DamageTaken(AActor* DamagedActor,float Damage,const UDamageType* DamageType,class AController* Instigator,AActor* DamageCauser)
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
float UHealthTwoComponent::GetCurrentHealth() const
{
	return CurrentHealth;
}