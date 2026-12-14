// Fill out your copyright notice in the Description page of Project Settings.


#include "ProcMeshStati.h"
#include "KismetProceduralMeshLibrary.h"

// Sets default values
AProcMeshStati::AProcMeshStati()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	procMesh = CreateDefaultSubobject<UProceduralMeshComponent>("Proc Mesh");
	baseMesh = CreateDefaultSubobject<UStaticMeshComponent>("Base Mesh");

	RootComponent = procMesh;
	baseMesh->SetupAttachment(procMesh);

}

// Called when the game starts or when spawned
void AProcMeshStati::BeginPlay()
{
	Super::BeginPlay();
	
}

void AProcMeshStati::PostActorCreated()
{
	Super::PostActorCreated();
	GetMeshData();
}

void AProcMeshStati::PostLoad()
{
	Super::PostLoad();
	GetMeshData();
}

// Called every frame
void AProcMeshStati::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AProcMeshStati::GetMeshData()
{
	UStaticMesh* mesh = baseMesh->GetStaticMesh();
	if (mesh)
	{
		UKismetProceduralMeshLibrary::GetSectionFromStaticMesh(mesh, 0, 0, Vertices, Triangles, Normals, UVs,  Tangents);
		procMesh->UpdateMeshSection(0, Vertices, Normals, UVs, UpVertexColors, Tangents);
		CreateMesh();
	}
}

void AProcMeshStati::CreateMesh()
{
	if (baseMesh)
	{
		procMesh->CreateMeshSection(0, Vertices, Triangles, Normals, UVs, UpVertexColors, Tangents, true);
	}
}

