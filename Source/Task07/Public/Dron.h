// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h" // FInputActionValue
#include "Dron.generated.h"

class USpringArmComponent;
class UCameraComponent;
// class UFloatingPawnMovement; //

UCLASS()
class TASK07_API ADron : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADron();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float NormalArmLength = 100.0f; // 기본 카메라 거리
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float SprintArmLength = 300.0f;
	
private:
	// 카메라 거리
	float CameraArmLength;
	// float VerticalVelocity = .0f;
	
protected:
	// Called to bind functionality to input
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dron|Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Components")
	UStaticMeshComponent* StaticMeshComp;
	
	UPROPERTY()
	FVector MoveInput; // WASD
	UPROPERTY()
	FVector2D LookInput; // Camera
	UPROPERTY()
	FVector Velocity; // Speed
	UPROPERTY()
	float RotateInput;
	UPROPERTY ()
	bool IsGrounded;
	// 이동 속도
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Movement")
	float MoveSpeed = 800.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Movement")
	float NormalSpeed = 800.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Movement")
	float SprintSpeed = 1200.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Movement")
	float TurnSpeed;
	UPROPERTY(EditAnywhere, Category = "Dron|Movement")
	float GroundSpeedFactor = 0.3f; // 지상 속도 제한 (30% 수준으로 느리게)
	UPROPERTY(EditAnywhere, Category = "Dron|Movement")
	float VerticalVelocity = 0.0f; 
	// 중력
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Movement")
	float Gravity;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Movement")
	// 드론 기울기
	float MaxTiltAngle = 15.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dron|Movement")
	float TiltSpeed = 5.0f;
	
	UFUNCTION()
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UFUNCTION()
	void Move(const FInputActionValue& Value); // const: 참조된 객체는 수정 못함
	UFUNCTION()
	void MoveStop(const FInputActionValue& Value);
	UFUNCTION()
	void Rotate(const FInputActionValue& Value);
	UFUNCTION()
	void RotateStop(const FInputActionValue& Value);
	UFUNCTION()
	void Look(const FInputActionValue& Value);
	UFUNCTION()
	void LookStop(const FInputActionValue& Value);
	UFUNCTION()
	void Sprint(const FInputActionValue& Value);
	UFUNCTION()
	void SprintStop(const FInputActionValue& Value);
	
	virtual void Tick(float DeltaTime) override;
};