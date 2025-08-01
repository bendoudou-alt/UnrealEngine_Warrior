// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WarriorEnemyGameplayAbility.h"
#include "Charactors/WarriorEnemyCharactor.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Warrior_GamePlay_Tags.h"
#include "Components/Combat/EnemyCombatComponent.h"

AWarriorEnemyCharactor* UWarriorEnemyGameplayAbility::GetEnemyCharactorFromActorInfo()
{
    if (!CachedWarriorEnemyCharactor.IsValid())
    {
        CachedWarriorEnemyCharactor = Cast<AWarriorEnemyCharactor>(CurrentActorInfo->AvatarActor);
    }
    return CachedWarriorEnemyCharactor.IsValid() ? CachedWarriorEnemyCharactor.Get() : nullptr;
}

UEnemyCombatComponent* UWarriorEnemyGameplayAbility::GetEnemyCombatComponentFromActorInfo()
{

    return GetEnemyCharactorFromActorInfo()->GetEnemyCombatComponent();
}

FGameplayEffectSpecHandle UWarriorEnemyGameplayAbility::MakeEnemyDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, const FScalableFloat& InDamageScalableFloat)
{
    check(EffectClass);

    FGameplayEffectContextHandle ContextHandle = GetWarriorAbilitySystemComponentFromActorInfo()->MakeEffectContext();
    ContextHandle.SetAbility(this);
    ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
    ContextHandle.AddInstigator(GetAvatarActorFromActorInfo(), GetAvatarActorFromActorInfo());

    FGameplayEffectSpecHandle EffectSpecHandle = GetWarriorAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(
        EffectClass,
        GetAbilityLevel(),
        ContextHandle
    );

    EffectSpecHandle.Data->SetSetByCallerMagnitude(
        WarriorGameTags::Shared_SetByCaller_BaseDamage,
        InDamageScalableFloat.GetValueAtLevel(GetAbilityLevel())
    );

    return EffectSpecHandle;
}
