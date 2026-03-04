// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoadSpawner.generated.h"

UCLASS()
class ENDLESSRUN_API ARoadSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARoadSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USceneComponent* RootScene;
	//
	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	// class UStaticMeshComponent* MyStaticMesh;
	
	// Blueprint class của đoạn đường (Road Tile)
	UPROPERTY(EditAnywhere, Category = "Spawner")
	TSubclassOf<AActor> RoadTileClass;

	// Số lượng đoạn đường tạo ra ban đầu
	UPROPERTY(EditAnywhere, Category = "Spawner")
	int32 InitialTileCount = 5;

	// Độ dài của mỗi đoạn đường (phải khớp với mesh asset)
	UPROPERTY(EditAnywhere, Category = "Spawner")
	float TileLength = 2000.0f;

	// Tọa độ X mà tại đó tile sẽ bị thu hồi (sau lưng nhân vật)
	UPROPERTY(EditAnywhere, Category = "Spawner")
	float DespawnThreshold = 500.0f;

	UPROPERTY()
	TArray<TObjectPtr<AActor>> ActiveTiles;

	void SpawnInitialTiles();
	void RecycleTile();
	
	// Thay vì tính toán bằng số, ta lấy tọa độ từ Arrow của Tile cuối cùng
	FVector GetAttachLocation(AActor* Tile);

};
