// Fill out your copyright notice in the Description page of Project Settings.


#include "TankTrack.h"

UTankTrack::UTankTrack()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UTankTrack::BeginPlay()
{
	Super::BeginPlay();
	OnComponentHit.AddDynamic(this, &UTankTrack::OnHit);
}

void UTankTrack::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	UE_LOG(LogTemp, Warning, TEXT("Hit: %s | Other: %s | Location: %s"),
		*HitComponent->GetName(),
		*OtherActor->GetName(),
		*Hit.Location.ToString());
	//UE_LOG(LogTemp, Warning, TEXT("UTankTrack:: %s throttle: %f"), *(GetName()), CurrentThrottle);
	//DriveTrack();
	//ApplySidewaysForce();
	//CurrentThrottle = 0;
}

void UTankTrack::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	DriveTrack();
	ApplySidewaysForce();
	CurrentThrottle = 0;
}

void UTankTrack::ApplySidewaysForce()
{
	auto DeltaTime = GetWorld()->GetDeltaSeconds();
	//UE_LOG(LogTemp, Warning, TEXT("UTankTrack::TickComponent"));
	auto SlippageSpeed = FVector::DotProduct(GetRightVector(), GetComponentVelocity());

	auto TankRoot = Cast<UStaticMeshComponent>(GetOwner()->GetRootComponent());
	auto CorrectionAcceleration = -SlippageSpeed / DeltaTime * GetRightVector();
	auto CorrectionForce = (TankRoot->GetMass() * CorrectionAcceleration) / 2;
	TankRoot->AddForce(CorrectionForce);
}


void UTankTrack::SetThrottle(float Throttle) {
	CurrentThrottle = FMath::Clamp<float>(CurrentThrottle + Throttle, -1, 1);
	//CurrentThrottle = CurrentThrottle + Throttle;
	//auto ForceApplied = GetForwardVector() * Throttle * TrackMaxDrivingForce;
	//auto ForceLocation = GetComponentLocation();
	////UE_LOG(LogTemp, Warning, TEXT("Fore applied: %s tForceLocation: %s"), *(ForceApplied.ToString()), *(ForceLocation.ToString()));

	//auto TankRoot = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());
	//TankRoot->AddForceAtLocation(ForceApplied, ForceLocation);
}

void UTankTrack::DriveTrack()
{
	auto ForceApplied = GetForwardVector() * CurrentThrottle * TrackMaxDrivingForce;
	auto ForceLocation = GetComponentLocation();
	//UE_LOG(LogTemp, Warning, TEXT("Fore applied: %s tForceLocation: %s"), *(ForceApplied.ToString()), *(ForceLocation.ToString()));

	auto TankRoot = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());
	TankRoot->AddForceAtLocation(ForceApplied, ForceLocation);
	
}

