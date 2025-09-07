// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePawn.h"

#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Projectile.h"
#include "Particles/ParticleSystem.h"


// Sets default values (THIS IS A CONSTRUCTOR)
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//construct a capsule component
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Collider"));
	//make it the root component
	SetRootComponent(CapsuleComp);

	//construct the base mesh and attach to the root capsule component
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	//attach to the root
	BaseMesh->SetupAttachment(CapsuleComp);

	//create the turret
	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh"));
	//attach to basemesh
	TurretMesh->SetupAttachment(BaseMesh);

	//construct the scene component & attach to the turret
	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(TurretMesh);
}

//handles when something dies
void ABasePawn::HandleDestruction()
{
	//visual death effect when either pawn dies
	if (DeathParticles)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, DeathParticles,GetActorLocation(),GetActorRotation());

	}
	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this,DeathSound,GetActorLocation());
	}
	if (DeathCameraShakeClass)
	{
		GetWorld()->GetFirstPlayerController()->ClientStartCameraShake(DeathCameraShakeClass);
	}
	
	
}


void ABasePawn::RotateTurret(FVector LookAtTarget)
{
	//Vector from the turretmesh to the lookatTarget
	FVector ToTarget = LookAtTarget - TurretMesh->GetComponentLocation();

	//zeroing it out
	//controls with rotation
	FRotator LookAtRotation = FRotator(0.f,ToTarget.Rotation().Yaw,0.f);

	//slows down the rotation and sets the rotation location
	TurretMesh->SetWorldRotation(
		FMath::RInterpTo(
			TurretMesh->GetComponentRotation(),
			LookAtRotation,
			UGameplayStatics::GetWorldDeltaSeconds(this),
			25.f));

	
}

//shoots projectiles works for both child classes
void ABasePawn::Fire()
{
	//this is where the projectile would spawn from (where it's fired from)
	FVector Location = ProjectileSpawnPoint->GetComponentLocation();
    FRotator Rotation = ProjectileSpawnPoint->GetComponentRotation();

	//parameters are UCLASS(ProjectileClass, FVector(Location), Frotator(Rotation)
	//auto allows the complier to figure out the type assigned to the variable
	AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass,Location,Rotation);
	//when pawn spawns a projectile sets projectile owner
	Projectile->SetOwner(this);
	
	//draw a debug sphere
	// DrawDebugSphere(
	// 	GetWorld(),
	// 	ProjectileSpawnPointLocation,
	// 	25.f,
	// 	12,
	// 	FColor::Red,
	// 	false,
	// 	3.f);
	




}





