// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
#include "Engine/Engine.h"
// Sets default values
AMyActor::AMyActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	times = 0;
	total_dist = 0;
	event_times = 0;

}


void AMyActor::MoveActor(FVector Offset) {
	FVector CurrentLocation = GetActorLocation() + Offset;
	SetActorLocation(CurrentLocation);
}
void AMyActor::TurnActor(FRotator Rotation) {
	FRotator CurrentRotation = GetActorRotation() + Rotation;
	SetActorRotation(CurrentRotation);
}

void AMyActor::RandomMove() {
	TArray<float> RandArray;
	RandArray.Init(0.f, 6);
	for (int i = 0; i < 6; ++i) {
		RandArray[i] = FMath::FRandRange(-50.f, 50.f);
	}

	FVector beforeLoc = GetActorLocation();
	FVector Offset = (FVector(RandArray[0], RandArray[1], RandArray[2]));
	FRotator Rotation = (FRotator(RandArray[3], RandArray[4], RandArray[5]));

	MoveActor(Offset);
	TurnActor(Rotation);

	total_dist += FVector::Dist(beforeLoc, GetActorLocation());
}
void AMyActor::TriggerEvent() {

	FVector curLoc = GetActorLocation();
	FRotator curRot = GetActorRotation();
	SetActorLocation(FVector(curLoc.X * -1, curLoc.Y * -1, curLoc.Z * -1));
	SetActorRotation(FRotator(curRot.Pitch * -1, curRot.Yaw * -1, curRot.Roll * -1));

}

void AMyActor::FinalReport() {
	SetActorTickEnabled(false);
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("%s : %f"), UTF8_TO_TCHAR(u8"총 이동 거리"), total_dist));
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("%s : %d"), UTF8_TO_TCHAR(u8"총 이벤트 발생 횟수"), event_times));
	}
}
// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	FVector StartLocation = FVector(0.f, 50.f, 0.f);
	SetActorLocation(StartLocation);
	FString LocationString = FString::Printf(TEXT("%s : %s"), UTF8_TO_TCHAR(u8"현재 위치"), *StartLocation.ToString());
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, LocationString);
	}
	Super::BeginPlay();



}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	times += 1;

	int32 start_event = FMath::RandRange(0, 1);
	if (start_event) {
		event_times += 1;
		TriggerEvent();
	}

	RandomMove();

	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("[%d%s : %s"), times, UTF8_TO_TCHAR(u8"번째 이동] 현재 좌표"), *GetActorLocation().ToString()));
	}

	if (times == 10) {
		FinalReport();
	}
}

