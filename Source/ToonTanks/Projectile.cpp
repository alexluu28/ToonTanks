// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"
#include "GameFramework/PlayerController.h"

// Sets default values
AProjectile::AProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//construct the projectile unit
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Projectile Mesh"));
	//make it the root component
	SetRootComponent(ProjectileMesh);

	//construct the ProjectileMovementComponent
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement Component"));
	ProjectileMovementComponent->MaxSpeed = 1300.f;
	ProjectileMovementComponent->InitialSpeed = 1300.f;

	//smoke trail component
	TrailParticles = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("Smoke Trail"));
	TrailParticles->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();

	//when projectile hits a component it calls the OnHit function
	ProjectileMesh->OnComponentHit.AddDynamic(this,&AProjectile::OnHit);

	//play sound ingame
	if (LaunchSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, LaunchSound, GetActorLocation());
	}
	
}

// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
//when an actor is hit by a projectile
//this function is bound to OnComponentHit
void AProjectile::OnHit(UPrimitiveComponent* HitComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	//this is the owner of the projectile
	AActor* MyOwner = GetOwner();
	if (MyOwner == nullptr)
	{
		Destroy();
		return;
	}

	//Event Instigator aka Damage Instigator
	AController* MyOwnerInstigator = MyOwner->GetInstigatorController();

	//Damage Type
	UClass* DamageTypeClass = UDamageType::StaticClass();

	//execute if OtherActor is not null && OtherActor is not same as the current actor and not the same as the owner of current actor
	if (OtherActor && OtherActor != this && OtherActor != MyOwner)
	{
		//On hit we call this, we apply this damage event and ONTakenAnyDamage will respond to it
		UGameplayStatics::ApplyDamage(OtherActor,Damage,MyOwnerInstigator,this,DamageTypeClass);

		//spawn particles when we hit
		if (HitParticles)
		{
			//parameters -> World context object, particle system, location, rotation
			UGameplayStatics::SpawnEmitterAtLocation(this, HitParticles,GetActorLocation(),GetActorRotation());
		}

		//play sound effect on hit
		if (HitSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this,HitSound,GetActorLocation());
		}
		//shakes the camera on hit
		if (HitCameraShakeClass)
		{
			GetWorld()->GetFirstPlayerController()->ClientStartCameraShake(HitCameraShakeClass);
		}
	}
	//on hit, we destroy the projectile
	Destroy();
}
