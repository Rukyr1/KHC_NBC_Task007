// Fill out your copyright notice in the Description page of Project Settings.


#include "Dron.h"

#include "DronController.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
//#include "GameFramework/FloatingPawnMovement.h" //


// Sets default values
ADron::ADron()
{
	// RootComponent 생성
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
	
	// 드론 StaticMesh 생성
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot); // Root에 붙이기
	
	// 이동
	//UFloatingPawnMovement* PawnMovementComp = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Movement"));
	
	// 카메라 거리
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = NormalArmLength;
	// 카메라가 바닥이나 벽에 걸려서 안 멀어지는 현상 방지
	SpringArmComp->bDoCollisionTest = false;
	
	// 카메라 회전
	SpringArmComp->bUsePawnControlRotation = false;
	SpringArmComp->bInheritPitch = false; // 카메라 따로
	SpringArmComp->bInheritYaw = true; // 드론 방향으로 따라가게
	// SpringArmComp->bInheritRoll = false;
	
	// Tick에서 회전 구현
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	// 카메라 생성
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp);
	//CameraComp->bUsePawnControlRotation = false;
	
	PrimaryActorTick.bCanEverTick = true;
	
	// Movement
	MoveSpeed = 800.0f; // 기본 속도
	NormalSpeed = 800.0f; // 기본 속도
	SprintSpeed = 1200.0f; // 달리기 속도
	TurnSpeed = 100.0f; // 회전 속도
	Gravity = -1000.0f; // 중력
	
	//CameraArmLength = 100.0f;
	NormalArmLength = 100.0f; // 기본 카메라 거리
	SprintArmLength = 250.0f;
	
	// Default
	MoveSpeed = NormalSpeed;
	CameraArmLength = NormalArmLength;
	
	// Initialize
	Velocity = FVector::ZeroVector;
	MoveInput = FVector::ZeroVector;
	LookInput = FVector2D::ZeroVector;
}

void ADron::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ADronController* DronController = Cast<ADronController>(GetController()))
		{
			if (DronController->MoveAction)
			{
				EnhancedInput->BindAction(DronController->MoveAction, ETriggerEvent::Triggered, this, &ADron::Move);
				EnhancedInput->BindAction(DronController->MoveAction, ETriggerEvent::Completed, this, &ADron::MoveStop);
			}
			
			if (DronController->LookAction)
			{
				EnhancedInput->BindAction(DronController->LookAction, ETriggerEvent::Triggered, this, &ADron::Look);
				EnhancedInput->BindAction(DronController->LookAction, ETriggerEvent::Completed, this, &ADron::LookStop);
			}
			
			if (DronController->SprintAction)
			{
				EnhancedInput->BindAction(DronController->SprintAction, ETriggerEvent::Started, this, &ADron::Sprint);
				EnhancedInput->BindAction(DronController->SprintAction, ETriggerEvent::Completed, this, &ADron::SprintStop);
			}
		}
	}
}

void ADron::Move(const FInputActionValue& Value)
{
	if (!Controller)
	{
		return;
	}
	MoveInput = Value.Get<FVector>();
}
void ADron::MoveStop(const FInputActionValue& Value)
{
	MoveInput = FVector::ZeroVector;
}

void ADron::Rotate(const FInputActionValue& Value)
{
}
void ADron::RotateStop(const FInputActionValue& Value)
{
}

void ADron::Sprint(const FInputActionValue& Value)
{
	MoveSpeed = SprintSpeed;
	//CameraArmLength = SprintArmLength;
	UE_LOG(LogTemp, Warning, TEXT("Sprint Key Pressed! Current Speed: %f"), MoveSpeed);
}
void ADron::SprintStop(const FInputActionValue& Value)
{
	MoveSpeed = NormalSpeed;
	//CameraArmLength = NormalArmLength;
}

void ADron::Look(const FInputActionValue& Value)
{
	LookInput = Value.Get<FVector2D>();
	
	// AddControllerYawInput(LookInput.X);
	// AddControllerPitchInput(LookInput.Y);
}

void ADron::LookStop(const FInputActionValue& Value)
{
	LookInput = FVector2D::ZeroVector;
}

void ADron::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 카메라 타겟팅
	SpringArmComp->TargetArmLength = FMath::FInterpTo(SpringArmComp->TargetArmLength, CameraArmLength, DeltaTime, 5.0f);
	// 회전 처리
	// Yaw: 드론 본체, Pitch: 카메라만
	AddActorLocalRotation(FRotator(0.0f, LookInput.X * TurnSpeed * DeltaTime, 0.0f));
	
	FRotator CameraArmRotation = SpringArmComp->GetRelativeRotation();
	CameraArmRotation.Pitch = FMath::Clamp(CameraArmRotation.Pitch + (LookInput.Y * TurnSpeed * DeltaTime), -80.0f, 80.0f);
	CameraArmRotation.Roll = 0.0f;
	SpringArmComp->SetRelativeRotation(CameraArmRotation);
	
	FRotator CameraRotation = CameraComp->GetComponentRotation();
	FRotator MoveRotation(0, CameraRotation.Yaw, 0);
	
	FVector Forward = FRotationMatrix(MoveRotation).GetUnitAxis(EAxis::X);
	FVector Right   = FRotationMatrix(MoveRotation).GetUnitAxis(EAxis::Y);
	//FVector Up      = FVector::UpVector;

	// 지면 충돌
	FHitResult HitResult;
	FVector TraceStart = GetActorLocation();
	FVector TraceEnd = TraceStart + (FVector::DownVector * 50.0f); // 드론 높이에 맞춰 50.0f 조절
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(this);
	bool bOnGround = GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, TraceParams);

	float CurrentMoveSpeed = MoveSpeed;
	if (bOnGround)
	{
		CurrentMoveSpeed *= .3f;
	}
	
	FVector HorizontalMove = (Forward * MoveInput.X) + (Right * MoveInput.Y);
	if (!HorizontalMove.IsNearlyZero())
	{
		HorizontalMove.Normalize();
	}
	
	// 수직 속도
	if (MoveInput.Z > 0.0f)
	{
		VerticalVelocity = MoveInput.Z * MoveSpeed;
	}
	else if (bOnGround)
	{
		
		if (VerticalVelocity < 0.0f)
		{
			VerticalVelocity = 0.0f;
		}
	}
	else
	{
		VerticalVelocity += Gravity * DeltaTime;
	}

	
	// 최종 이동 적용 (수평 + 수직)
	//FVector FinalVelocity = (HorizontalMove * MoveSpeed) + (FVector::UpVector * VerticalVelocity);
	FVector FinalVelocity = (HorizontalMove * CurrentMoveSpeed) + (FVector::UpVector * VerticalVelocity);
	AddActorWorldOffset(FinalVelocity * DeltaTime, true);

	
	float TargetPitch = MoveInput.X * -15.0f; // 기울기 각도 15도
	float TargetRoll  = MoveInput.Y * 15.0f; 

	FRotator TargetMeshRotation = FRotator(TargetPitch, 0.0f, TargetRoll);

	FRotator CurrentMeshRotation = StaticMeshComp->GetRelativeRotation();
	FRotator NewMeshRotation = FMath::RInterpTo(
		CurrentMeshRotation, 
		TargetMeshRotation, 
		DeltaTime, 
		5.0f // 기울기 속도
	);

	StaticMeshComp->SetRelativeRotation(NewMeshRotation);
}
