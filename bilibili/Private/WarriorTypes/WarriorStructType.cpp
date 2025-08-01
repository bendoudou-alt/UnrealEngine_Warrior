// Fill out your copyright notice in the Description page of Project Settings.


#include "WarriorTypes/WarriorStructType.h"
#include "AbilitySystem/Abilities/WarriorHeroGameplayAbility.h"
bool FWarriorHeroAblilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant;
}
