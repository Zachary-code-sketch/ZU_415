#include "CubeDMIMod.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Components/BoxComponent.h"
#include "ZU_415Character.h"

ACubeDMIMod::ACubeDMIMod()
{
	PrimaryActorTick.bCanEverTick = true;

	cubeMesh = CreateDefaultSubobject<UStaticMeshComponent>("Cube Mesh");
	boxComp = CreateDefaultSubobject<UBoxComponent>("Box Component");

	RootComponent = boxComp;
	cubeMesh->SetupAttachment(boxComp);
}

void ACubeDMIMod::BeginPlay()
{
	Super::BeginPlay();

	boxComp->OnComponentBeginOverlap.AddDynamic(this, &ACubeDMIMod::OnOverlapBegin);

	if (baseMat)
	{
		dmiMat = UMaterialInstanceDynamic::Create(baseMat, this);
		if (cubeMesh)
		{
			cubeMesh->SetMaterial(0, dmiMat);
		}
	}
}

void ACubeDMIMod::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACubeDMIMod::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AZU_415Character* overlappedActor = Cast<AZU_415Character>(OtherActor);

	if (overlappedActor)
	{
		float ranNumX = UKismetMathLibrary::RandomFloatInRange(-1.0f, 1.0f);
		float ranNumY = UKismetMathLibrary::RandomFloatInRange(-1.0f, 1.0f);
		float ranNumZ = UKismetMathLibrary::RandomFloatInRange(-1.0f, 1.0f);

		FLinearColor randColor = FLinearColor(ranNumX, ranNumY, ranNumZ, 1.f);

		if (dmiMat)
		{
			dmiMat->SetVectorParameterValue(FName("Color"), randColor);
			dmiMat->SetScalarParameterValue(FName("Darkness"), ranNumX);

			if (colorP)
			{
				UNiagaraComponent* particleComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), colorP, GetActorLocation(), GetActorRotation());
				if (particleComp)
				{
					particleComp->SetVariableVec4(FName("Color"), randColor);
				}
			}
		}
	}
}