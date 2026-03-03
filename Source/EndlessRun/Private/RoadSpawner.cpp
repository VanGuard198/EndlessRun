// Fill out your copyright notice in the Description page of Project Settings.


#include "RoadSpawner.h"
#include "GameMode_ELR.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"





// Sets default values
ARoadSpawner::ARoadSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	{
		
		RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
		RootComponent = RootScene; // Gán làm Root chính thức của Actor
	// 	
	// 	// 1. Khởi tạo Component
	// 	MyStaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Add mesh vao day"));
	// 	// AttachedPoint = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Add AttachedPoint vao day"));
	// 	MyStaticMesh->SetupAttachment(RootComponent);
	// 	
	}

}

// Called when the game starts or when spawned
void ARoadSpawner::BeginPlay()
{
	Super::BeginPlay();
	SpawnInitialTiles();
}

void ARoadSpawner::SpawnInitialTiles()
{
	if (!RoadTileClass) return;

	for (int32 i = 0; i < InitialTileCount; i++)
	{
		// Spawn các đoạn đường nối tiếp nhau trên trục X
		FVector SpawnLocation = GetActorLocation() + FVector(i * TileLength, 0, 0);
		AActor* NewTile = GetWorld()->SpawnActor<AActor>(RoadTileClass, SpawnLocation, FRotator::ZeroRotator);
		
		if (NewTile)
		{
			ActiveTiles.Add(NewTile);
		}
	}
}

void ARoadSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Lấy tốc độ từ GameMode
	AGameMode_ELR* GM = Cast<AGameMode_ELR>(UGameplayStatics::GetGameMode(GetWorld()));
	if (!GM) return;

	float MoveAmount = GM->CurrentSpeed * DeltaTime;

	// Di chuyển tất cả các đoạn đường ngược về phía nhân vật (trục -X)
	for (AActor* Tile : ActiveTiles)
	{
		FVector NewLocation = Tile->GetActorLocation();
		NewLocation.X -= MoveAmount;
		Tile->SetActorLocation(NewLocation);
	}

	// Kiểm tra xem đoạn đường đầu tiên đã vượt quá ngưỡng chưa
	if (ActiveTiles.Num() > 0 && ActiveTiles[0]->GetActorLocation().X < DespawnThreshold)
	{
		RecycleTile();
	}
	
	if (GM) 
	{
		// In tốc độ ra màn hình để kiểm tra
		GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Yellow, FString::Printf(TEXT("Current Speed: %f"), GM->CurrentSpeed));
	}
	else 
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Red, TEXT("GameMode không đúng class GameMode_ELR!"));
	}
}

void ARoadSpawner::RecycleTile()
{
	// Lấy đoạn đường ở đầu mảng (vừa đi qua nhân vật)
	TObjectPtr<AActor> TileToMove = ActiveTiles[0];
	ActiveTiles.RemoveAt(0);

	// Lấy vị trí của đoạn đường cuối cùng hiện tại
	AActor* LastTile = ActiveTiles.Last();
	FVector NewLocation = LastTile->GetActorLocation() + FVector(TileLength, 0, 0);

	// "Nhảy" đoạn đường cũ lên phía trước
	TileToMove->SetActorLocation(NewLocation);

	// Đưa lại vào cuối mảng để tiếp tục vòng lặp
	ActiveTiles.Add(TileToMove);
	
	// Ở đây bạn có thể thêm logic để spawn ngẫu nhiên Asset vật phẩm/chướng ngại vật trên Tile vừa recycle
} 


// // Called every frame
// void ARoadSpawner::Tick(float DeltaTime)
// {
// 	Super::Tick(DeltaTime);
//
// }

