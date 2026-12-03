// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CubeDMIMod.generated.h"
#include "NiagraFunctionLibrary.h"
#include "NiagraComponent.h"

class UNiagraSystem;

UCLASS()
class ZU_415_API ACubeDMIMod : public AActor
{
	GENERATED_BODY()



	UPROPERTY(EditAnywhere)
	UNiagraSystem* colorP;

public:	
	// Sets default values for this actor's properties
	ACubeDMIMod();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


	void ACubeDMIMod::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
	{
		Afirstperson415Character* IsOverlappingActor = Cast<Afirstperson415Character>(OtherActor);

		if (overlappedActor){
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
					UNiagraComponent* particleComp = UNiagraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), colorP, GetActorLocation(), GetActorRotation());
					particleComp->SetNiagraVariableVec4(FName("Color"), randColor);
				}
				UNiagraComponent* EParticleCollisionMode = UNiagraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), colorP, GetActorLocation(), GetActorRotation());

				particleComp->SetNiagraVariableVec4(FName("Color"), randColor);
			}
		}

};
