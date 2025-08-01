// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/GEExecCalc/GEExecCalc_DamageTaken.h"
#include "AbilitySystem/WarriorAttributeSet.h"
#include "WarriorDebugHelper.h"
#include "Warrior_GamePlay_Tags.h"

struct FWarriorDamageCapture
{
	//声明要捕获的属性
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower)

	DECLARE_ATTRIBUTE_CAPTUREDEF(DefencePower)

	DECLARE_ATTRIBUTE_CAPTUREDEF(DamageTaken)

	//构造函数，捕获上述声明的属性，注意这里使用的是宏，宏会产生隐形函数和变量，比如后续使用的AttackPowerDef（变量）
	FWarriorDamageCapture()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet,AttackPower,Source,false)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet,DefencePower,Target,false)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet,DamageTaken,Target,false)
	}
};

/**
 * 获取伤害捕获定义的单例
 * 避免每次计算都创建新的捕获定义对象
 */
static const FWarriorDamageCapture& GetWarriorDamageCapture()
{
	static FWarriorDamageCapture WarriorDamageCapture;
	return WarriorDamageCapture;
}


/**
 * 构造函数：初始化要捕获的相关属性
 */
UGEExecCalc_DamageTaken::UGEExecCalc_DamageTaken()
{
	///*slow way of doing capture*/
	//FProperty* AttackPowerProperty = FindFieldChecked<FProperty>(
	//	UWarriorAttributeSet::StaticClass(),
	//	GET_MEMBER_NAME_CHECKED(UWarriorAttributeSet, AttackPower)

	//);

	//FGameplayEffectAttributeCaptureDefinition AttackPowerCaptureDefinition(
	//	AttackPowerProperty,
	//	EGameplayEffectAttributeCaptureSource::Source,
	//	false
	//);

	//RelevantAttributesToCapture.Add(AttackPowerCaptureDefinition);
	// 
	//将属性捕获定义添加到执行计算器的相关属性列表中
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().AttackPowerDef);
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().DefencePowerDef);
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().DamageTakenDef);
}

/**
 * 执行伤害计算的核心函数
 * 根据捕获的属性和GameplayEffect中的标签计算最终伤害值
 */
void UGEExecCalc_DamageTaken::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	//获取正在执行这个伤害计算的 Gameplay Effect 实例,可以获得source和target的gameplay tags和SetByCaller
	const FGameplayEffectSpec EffectSpec = ExecutionParams.GetOwningSpec(); 

	/*EffectSpec.GetContext().GetSourceObject();
	EffectSpec.GetContext().GetAbility();
	EffectSpec.GetContext().GetInstigator();
	EffectSpec.GetContext().GetEffectCauser();*/

	//准备属性评估参数，包含源和目标的GameplayTags
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = EffectSpec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParameters.TargetTags = EffectSpec.CapturedTargetTags.GetAggregatedTags();

	//从攻击者捕获攻击力属性值
	float SourceAttackPower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetWarriorDamageCapture().AttackPowerDef, EvaluateParameters, SourceAttackPower);
	/*Debug::print(TEXT("SourceAttackPower"), SourceAttackPower);*/

	float BaseDamage = 0.f;
	int32 UsedLightAttackComboCount = 0;
	int32 UsedHeavyAttackComboCount = 0;

	//遍历所有SetByCaller标签，提取伤害计算所需的参数
	for (const TPair<FGameplayTag,float>& TagMagnitude: EffectSpec.SetByCallerTagMagnitudes)
	{
		if (TagMagnitude.Key.MatchesTagExact(WarriorGameTags::Shared_SetByCaller_BaseDamage))
		{
			BaseDamage = TagMagnitude.Value;
			/*Debug::print(TEXT("BaseDamage"), BaseDamage);*/
		}
		if (TagMagnitude.Key.MatchesTagExact(WarriorGameTags::Player_SetByCaller_AttackType_Light))
		{
			UsedLightAttackComboCount = TagMagnitude.Value;
			/*Debug::print(TEXT("UsedLightAttackComboCount"), UsedLightAttackComboCount);*/
		}
		if (TagMagnitude.Key.MatchesTagExact(WarriorGameTags::Player_SetByCaller_AttackType_Heavy))
		{
			UsedHeavyAttackComboCount = TagMagnitude.Value;
			/*Debug::print(TEXT("UsedHeavyAttackComboCount"), UsedHeavyAttackComboCount);*/
		}
	}

	//从受击者捕获防御力属性值
	float TargetDefencePower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetWarriorDamageCapture().DefencePowerDef, EvaluateParameters, TargetDefencePower);
	/*Debug::print(TEXT("TargetDefencePower"), TargetDefencePower);*/

	//轻攻击连击伤害加成计算（每多一次连击增加5%伤害)
	if (UsedLightAttackComboCount != 0)
	{
		const float DamageIncreasePercentLight = (UsedLightAttackComboCount - 1) * 0.05 + 1.f;

		BaseDamage *= DamageIncreasePercentLight;
		/*Debug::print(TEXT("ScaledBaseDamageLight"), BaseDamage);*/
	}

	//重攻击连击伤害加成计算（每次连击增加15%伤害）
	if (UsedHeavyAttackComboCount != 0)
	{
		const float DamageIncreasePercentHeavy = UsedHeavyAttackComboCount * 0.15f + 1.f;

		BaseDamage *= DamageIncreasePercentHeavy;
		/*Debug::print(TEXT("ScaledBaseDamageHeavy"), BaseDamage);*/
	}
	const float FinalDamageDone = BaseDamage * SourceAttackPower / TargetDefencePower;
	/*Debug::print(TEXT("FinalDamageDone"), FinalDamageDone);*/

	//如果计算出的伤害大于0，则应用到目标的DamageTaken属性上
	if (FinalDamageDone > 0.f)
	{
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(
				GetWarriorDamageCapture().DamageTakenProperty,
				EGameplayModOp::Override,
				FinalDamageDone
			)
		);
	}
}
