// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralMeshComponent.h"
#include "ProcMeshStati.generated.h"

UCLASS()
class ZU_415_API AProcMeshStati : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProcMeshStati();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PostActorCreated() override;

	virtual void PostLoad() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY()
	TArray<FVector> Vertices;

	UPROPERTY()
	TArray<int> Triangles;

	UPROPERTY()
	TArray<FVector> Normals;

	TArray<FVector2D> UVs;

	UPROPERTY()
	TArray<FLinearColor> VertexColors;
	
	TArray<FColor> UpVertexColors;

	TArray<FProcMeshTangent> Tangents;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* baseMesh;

private:
	UProceduralMeshComponent* procMesh;
	void GetMeshData();
	void CreateMesh();


};
