#include "GameMode_ELR.h"

AGameMode_ELR::AGameMode_ELR()
{
	// Phải bật Tick thì GameMode mới có thể cập nhật tốc độ theo thời gian
	PrimaryActorTick.bCanEverTick = true;
}

void AGameMode_ELR::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Chỉ tăng tốc nếu chưa đạt đến giới hạn MaxSpeed
	if (CurrentSpeed < MaxSpeed)
	{
		CurrentSpeed += SpeedIncrement * DeltaTime;
		
		// Đảm bảo không vượt quá MaxSpeed sau khi cộng
		CurrentSpeed = FMath::Clamp(CurrentSpeed, 0.0f, MaxSpeed);
	}
}