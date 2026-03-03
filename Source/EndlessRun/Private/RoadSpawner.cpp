// Fill out your copyright notice in the Description page of Project Settings.


#include "RoadSpawner.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ARoadSpawner::ARoadSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	{
		
		RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
		RootComponent = RootScene; // Gán làm Root chính thức của Actor
		
		// 1. Khởi tạo Component
		MyStaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Add mesh vao day"));
		// AttachedPoint = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Add AttachedPoint vao day"));
		MyStaticMesh->SetupAttachment(RootComponent);
		
	}

}

// Called when the game starts or when spawned
void ARoadSpawner::BeginPlay()
{
	Super::BeginPlay();
}

 


// Called every frame
void ARoadSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

