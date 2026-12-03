// Fill out your copyright notice in the Description page of Project Settings.


#include "Variant_Shooter/Weapons/firstperson415projectile.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/DecalComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values

ballMesh = CreateDefaultSubobject<UStaticMeshComponent>("Ball Mesh");

Afirstperson415projectile::Afirstperson415projectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void Afirstperson415projectile::BeginPlay()
{
	Super::BeginPlay();
	randColor = FLinearColor(UKismetMathLibrary::RandomFloatInRange_(0.f, 1.f), UKismetMathLibrary::RandomFloatInRange_(0.f, 1.f), UKismetMathLibrary::RandomFloatInRange_(0.f, 1.f), 1.f););

	dmiMat = UMaterialInstanceDynamic::Create(ProjMat, this);
	ballMesh->SetMaterial(0, dmiMat);

	dmiMat->SetVectorParameterValue("ProjColor", randColor);
	
}

void Afirstperson415projectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherComp != nullptr) && OtherComp->IsSimulatingPhysics())
	{
		OtherComp->AddImpulseAtLocation(GetVelocity() * 100.0f, GetActorLocation());

		Destroy();
	}
	
	if (OtherActor != nullptr)
	{
		
		float frameNum = UKismetMathLibrary::RandomFloatInRange_(0.f, 3.f);
		
		auto Decal = UGameplayStatics::SpawnDecalAtLocation(GetWorld(), DecalMaterial, FVector(UKismetMathLibrary::RandomFloatInRange_(20.f, 40.f)), Hit.Location, Hit.Normal.Rotation(), 0.f);
		auto MatInstance = Decal->CreateDynamicMaterialInstance();
		
		MatInstance->SetVectorParameterValue("Color", randColor);
		MatInstance->SetScalarParameterValue("Frame", frameNum);
	}

	if (colorP) {
		UNiagraComponent* particleComp = UNiagraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), colorP, GetActorLocation(), GetActorRotation());
		particleComp->SetNiagraVariableVec4(FName("Color"), randColor);
		ballMesh->DestroyComponent();
		CollisionComp->BodyInstance->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	}

}

// Called every frame
void Afirstperson415projectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

