// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class CPPPROJECT_API AMyActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMyActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "MyActor")
	void MoveActor(FVector Offset);

	UFUNCTION(BlueprintCallable, Category = "MyActor")
	void TurnActor(FRotator Rotation);

	UFUNCTION(BlueprintCallable, Category = "MyActor")
	void RandomMove();

	UFUNCTION(BlueprintCallable, Category = "MyActor")
	void TriggerEvent();
private:
	int32 times;
	double total_dist;
	int32 event_times;
	void FinalReport();

};
