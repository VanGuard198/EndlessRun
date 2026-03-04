#include "RoadSpawner.h"
#include "GameMode_ELR.h"
#include "Kismet/GameplayStatics.h"

ARoadSpawner::ARoadSpawner()
{
    PrimaryActorTick.bCanEverTick = true;

    RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
    RootComponent = RootScene;
}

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
        // i = 0 sẽ là đoạn đường nhân vật đang đứng lên ngay lúc đầu
        // i = 1, 2, 3, 4 sẽ nằm nối tiếp ở phía trước (trục X dương)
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

    AGameMode_ELR* GM = Cast<AGameMode_ELR>(UGameplayStatics::GetGameMode(GetWorld()));
    if (!GM) return;

    float MoveAmount = GM->CurrentSpeed * DeltaTime;

    // 1. Di chuyển toàn bộ các Asset đường về phía sau (-X)
    for (AActor* Tile : ActiveTiles)
    {
        if (Tile)
        {
            FVector NewLocation = Tile->GetActorLocation();
            NewLocation.X -= MoveAmount;
            Tile->SetActorLocation(NewLocation);
        }
    }

    // // 2. Kiểm tra Recycle: Nếu đuôi của đoạn đường đầu tiên (X + TileLength) 
    // // đã vượt qua vị trí Spawner (vị trí nhân vật) cộng thêm một khoảng offset
    // if (ActiveTiles.Num() > 0)
    // {
    //     float FrontTileEndPoint = ActiveTiles[0]->GetActorLocation().X + TileLength;
    //     float Threshold = GetActorLocation().X - DespawnThreshold;
    //
    //     if (FrontTileEndPoint < Threshold)
    //     {
    //         RecycleTile();
    //     }
    // }
    
}

FVector ARoadSpawner::GetAttachLocation(AActor* Tile)
{
    if (!Tile) return FVector::ZeroVector;

    // Tìm component có tên "NextSpawnPoint" trong Blueprint
    USceneComponent* Arrow = Cast<USceneComponent>(Tile->GetDefaultSubobjectByName(TEXT("NextSpawnPoint")));
    
    // Nếu tìm thấy Arrow, trả về vị trí World của nó, nếu không thì dùng công thức cũ làm dự phòng
    return Arrow ? Arrow->GetComponentLocation() : (Tile->GetActorLocation() + FVector(TileLength, 0, 0));
}

void ARoadSpawner::RecycleTile()
{
    if (ActiveTiles.Num() < 2) return;

    // 1. Lấy đoạn đường cũ nhất (đầu mảng)
    TObjectPtr<AActor> TileToMove = ActiveTiles[0];
    ActiveTiles.RemoveAt(0);

    // 2. Lấy đoạn đường đang nằm cuối cùng hiện tại
    AActor* LastTile = ActiveTiles.Last();
    
    // 3. Tính toán vị trí mới dựa trên Arrow của LastTile
    // Dùng hàm FindComponentByClass để tìm Arrow trong instance thực tế
    USceneComponent* NextPoint = LastTile->FindComponentByClass<USceneComponent>(); 
    // (Lưu ý: Nếu có nhiều component, nên dùng Tag hoặc Name để lọc chính xác Arrow)

    FVector NewLocation = LastTile->GetActorLocation() + FVector(TileLength, 0, 0);
    
    // Đảm bảo không bị lỗi "nhảy" ngược về quá khứ
    TileToMove->SetActorLocation(NewLocation);

    // 4. Đưa vào cuối mảng
    ActiveTiles.Add(TileToMove);
}