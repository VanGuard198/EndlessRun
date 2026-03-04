// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameMode_ELR.generated.h"


UCLASS()
class ENDLESSRUN_API AGameMode_ELR : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	
	AGameMode_ELR();
	
protected:
	virtual void Tick(float DeltaTime) override;

public:
	// /** Tốc độ di chuyển khởi đầu của các asset đường và vật phẩm */
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Runner Settings", meta = (ClampMin = "0.0"))
	// float CurrentSpeed = 800.0f;
	//
	// /** Tốc độ sẽ tăng thêm bao nhiêu đơn vị mỗi giây */
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Runner Settings", meta = (ClampMin = "0.0"))
	// float SpeedIncrement = 100.0f;
	//
	// /** Tốc độ tối đa mà game có thể đạt tới (để cân bằng độ khó) */
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Runner Settings", meta = (ClampMin = "0.0"))
	// float MaxSpeed = 10000.0f;
	
	// BlueprintCallable: Cho phép hàm này xuất hiện như một Node trong Blueprint
	// Category: Giúp bạn tìm thấy node này dễ dàng trong menu chuột phải
	UFUNCTION(BlueprintCallable, Category = "Game Logic")
	void UpdateGameSpeed(float DeltaTime);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Speed Logic")
	float CurrentSpeed = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Speed Logic")
	float MaxSpeed = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Speed Logic")
	float SpeedIncrement = 10.0f;
};
