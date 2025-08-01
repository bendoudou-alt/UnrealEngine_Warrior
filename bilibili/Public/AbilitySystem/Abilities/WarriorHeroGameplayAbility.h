// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WarriorGameplayAbility.h"
#include "WarriorHeroGameplayAbility.generated.h"
class AWarriorHeroCharactor;
class AWarriorHeroController;
/**
 * 
 */
UCLASS()
class BILIBILI_API UWarriorHeroGameplayAbility : public UWarriorGameplayAbility
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure,Category="Warrior|Ability")
	AWarriorHeroCharactor* GetHeroCharactorFromActorInfo();
	
	UFUNCTION(BlueprintPure,Category="Warrior|Ability")
	AWarriorHeroController* GetHeroControllerFromActorInfo();

	UFUNCTION(BlueprintPure,Category="Warrior|Ability")
	UHeroCombatComponent* GetHeroCombatComponentFromActorInfo();

	UFUNCTION(BlueprintPure,Category="Warrior|Ability")
	FGameplayEffectSpecHandle MakeHeroDamageSpecHandle(TSubclassOf<UGameplayEffect> EffectClass,float InWeaponBaseDamage, FGameplayTag InCurrentAttackTypeTag, int32 InUsedComboCount);
private:
	TWeakObjectPtr<AWarriorHeroCharactor> CachedWarriorHeroCharactor;
	TWeakObjectPtr<AWarriorHeroController> CachedWarriorHeroController;

};
