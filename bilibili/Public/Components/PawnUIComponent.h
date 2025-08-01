// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnExtensionComponentBase.h"
#include "PawnUIComponent.generated.h"

//委托类型的名称，通常以F开头，OnPercentChanged 表示这是一个关于百分比变化的事件。
//float: 参数的类型，表示百分比值
//newPercent: 参数的名称，用于回调函数中引用该值 
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPercentChangedDelegate, float, newPercent);
/**
 * 
 */
UCLASS()
class BILIBILI_API UPawnUIComponent : public UPawnExtensionComponentBase
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintAssignable)
	FOnPercentChangedDelegate OnCurrentHealthChanged;
};
