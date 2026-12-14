#include "Variant_Shooter/Weapons/firstperson415projectile.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/DecalComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PerlinProcTerrain.h"

Afirstperson415projectile::Afirstperson415projectile()
{
	PrimaryActorTick.bCanEverTick = false;

	// Initialize CollisionComponent and set it as Root
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComponent->InitSphereRadius(15.0f);
	CollisionComponent->BodyInstance.SetCollisionProfileName("Projectile");
	CollisionComponent->OnComponentHit.AddDynamic(this, &Afirstperson415projectile::OnHit);
	RootComponent = CollisionComponent;

	// Attach ballMesh to the CollisionComponent
	ballMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ball Mesh"));
	ballMesh->SetupAttachment(CollisionComponent);

	// Initialize ProjectileMovement
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovement->UpdatedComponent = CollisionComponent;
	ProjectileMovement->InitialSpeed = 3000.f;
	ProjectileMovement->MaxSpeed = 3000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = true;
}

void Afirstperson415projectile::BeginPlay()
{
	Super::BeginPlay();

	randColor = FLinearColor(
		UKismetMathLibrary::RandomFloatInRange(0.f, 1.f),
		UKismetMathLibrary::RandomFloatInRange(0.f, 1.f),
		UKismetMathLibrary::RandomFloatInRange(0.f, 1.f),
		1.f
	);

	if (ProjMat)
	{
		dmiMat = UMaterialInstanceDynamic::Create(ProjMat, this);
		ballMesh->SetMaterial(0, dmiMat);
		dmiMat->SetVectorParameterValue("ProjColor", randColor);
	}
}

void Afirstperson415projectile::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	GetWorldTimerManager().ClearTimer(DestructionTimer);
}

void Afirstperson415projectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherComp != nullptr) && OtherComp->IsSimulatingPhysics())
	{
		OtherComp->AddImpulseAtLocation(GetVelocity() * 100.0f, GetActorLocation());
		Destroy();
		return;
	}

	if (OtherActor != nullptr && DecalMaterial != nullptr)
	{
		float frameNum = UKismetMathLibrary::RandomFloatInRange(0.f, 3.f);

		UDecalComponent* Decal = UGameplayStatics::SpawnDecalAtLocation(
			GetWorld(),
			DecalMaterial,
			FVector(UKismetMathLibrary::RandomFloatInRange(20.f, 40.f)),
			Hit.Location,
			Hit.Normal.Rotation(),
			0.f
		);

		if (Decal)
		{
			UMaterialInstanceDynamic* MatInstance = Decal->CreateDynamicMaterialInstance();
			if (MatInstance)
			{
				MatInstance->SetVectorParameterValue("Color", randColor);
				MatInstance->SetScalarParameterValue("Frame", frameNum);
			}
		} APerlinProcTerrain* procTerrain = Cast<APerlinProcTerrain>(OtherActor);

		if (procTerrain)
		{
			procTerrain->AlterMesh(Hit.Location);
		}

	}

	if (colorP)
	{
		UNiagaraComponent* particleComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), colorP, GetActorLocation(), GetActorRotation());
		if (particleComp)
		{
			particleComp->SetNiagaraVariableVec4(FString("Color"), randColor);
		}

		if (ballMesh)
		{
			ballMesh->DestroyComponent();
		}

		// Fixed variable name and changed -> to . for BodyInstance
		CollisionComponent->BodyInstance.SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

// --- Stubbed template functions to prevent Linker Errors ---
void Afirstperson415projectile::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
}

void Afirstperson415projectile::ExplosionCheck(const FVector& ExplosionCenter) {}
void Afirstperson415projectile::ProcessHit(AActor* HitActor, UPrimitiveComponent* HitComp, const FVector& HitLocation, const FVector& HitDirection) {}
void Afirstperson415projectile::OnDeferredDestruction() { Destroy(); }
void Afirstperson415projectile::SetNoiseTag(const FName& Tag) { NoiseTag = Tag; }
