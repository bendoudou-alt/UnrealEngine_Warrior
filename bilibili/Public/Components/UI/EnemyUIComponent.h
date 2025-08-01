// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnUIComponent.h"
#include "EnemyUIComponent.generated.h"

class UWarriorWidgetBase;
/**
 * 
 */
UCLASS()
class BILIBILI_API UEnemyUIComponent : public UPawnUIComponent
{
	GENERATED_BODY()
	
public:
	//注册敌人绘制小部件
	UFUNCTION(BlueprintCallable)
	void RegisterEnemyDrawnWidgets(UWarriorWidgetBase* InWidgetToRegister);

	//移除敌人部件
	UFUNCTION(BlueprintCallable)
	void RemoveEnemyDrawnWidgetsIfAny();

private:
	TArray<UWarriorWidgetBase*> EnemyDrawnWidgets;
};
