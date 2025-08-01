// Fill out your copyright notice in the Description page of Project Settings.


#include "Charactors/WarriorBaseCharactor.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "MotionWarpingComponent.h"
#include "AbilitySystem/WarriorAttributeSet.h"
// Sets default values
AWarriorBaseCharactor::AWarriorBaseCharactor()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;


	GetMesh()->bReceivesDecals = false;
	
	WarriorAbilitySystemComponent = CreateDefaultSubobject<UWarriorAbilitySystemComponent>(TEXT("WarriorAbilitySystemComponent"));

	WarriorAttributeSet = CreateDefaultSubobject<UWarriorAttributeSet>(TEXT("WarriorAttributeSet"));

	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));
}

UAbilitySystemComponent* AWarriorBaseCharactor::GetAbilitySystemComponent() const
{
	return GetWarriorAbilitySystemComponent();
}

UPawnCombatComponent* AWarriorBaseCharactor::GetPawnCombatComponent() const
{
	return nullptr;
}

UPawnUIComponent* AWarriorBaseCharactor::GetPawnUIComponent() const
{
	return nullptr;
}

void AWarriorBaseCharactor::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (WarriorAbilitySystemComponent)
	{
		WarriorAbilitySystemComponent->InitAbilityActorInfo(this, this);

		ensureMsgf(!CharacterStartUpData.IsNull(),TEXT("Forget to assign start up data to %s"), *GetName());
		
	}

	
}


