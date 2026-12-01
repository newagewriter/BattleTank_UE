// Fill out your copyright notice in the Description page of Project Settings.


#include "TankAIController.h"

void ATankAIController::BeginPlay()
{
    Super::BeginPlay();
    auto PlayerTank = GetWorld()->GetFirstPlayerController()->GetPawn();
    if (!ensure(PlayerTank)) {
        UE_LOG(LogTemp, Warning, TEXT("AIController can't find player tank"));
    }
    else {
        UE_LOG(LogTemp, Warning, TEXT("AIController found player : %s"), *(PlayerTank->GetName()));
    }
}

void ATankAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    auto AimingComponent = GetPawn()->FindComponentByClass<UTankAimingComponent>();
    auto ControlledTank = Cast<ATank>(GetPawn());
    auto PlayerTank = GetWorld()->GetFirstPlayerController()->GetPawn();
    //UE_LOG(LogTemp, Warning, TEXT("TankController ticking"));
    if (!ensure(AimingComponent && PlayerTank)) {
        return;
    }
    MoveToActor(PlayerTank, AcceptanceRadius);

    AimingComponent->AimAt(PlayerTank->GetActorLocation());
    if (AimingComponent->GetFiringState() == EFiringStatus::Locked) 
    {
        AimingComponent->Fire(); // limit firing rate
    }
    
}
