// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Charactors/WarriorBaseCharactor.h"
#include "GameplayTagContainer.h"
#include "WarriorHeroCharactor.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UDataAsset_InputConfig;

class UHeroUIComponent;
struct FInputActionValue;
class UHeroCombatComponent;
/**
 * 
 */
UCLASS()
class BILIBILI_API AWarriorHeroCharactor : public AWarriorBaseCharactor
{
	GENERATED_BODY()
public:
	AWarriorHeroCharactor();

	//~ Begin PawnCombatInterface Interface.
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ End PawnCombatInterface Interface
protected:
	//~ Begin APawn Interface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface

	//~ Begin PawnUIComponent Interface.
	virtual UPawnUIComponent* GetPawnUIComponent() const override;
	//~ End PawnUIComponent Interface

	virtual UHeroUIComponent* GetHeroUIComponent() const override;


	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;



private:
#pragma region Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera",meta=(AllowPrivateAccess="true"));
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera",meta=(AllowPrivateAccess="true"));
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat",meta=(AllowPrivateAccess="true"));
	UHeroCombatComponent* HeroCombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"));
	UHeroUIComponent* HeroUIComponent;
#pragma endregion
	
#pragma region Inputs
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData",meta=(AllowPrivateAccess="true"));
	UDataAsset_InputConfig* InputConfigDataAsset;

	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
	void Input_SwitchTargetTriggered(const FInputActionValue& InputActionValue);
	void Input_SwitchTargetCompleted(const FInputActionValue& InputActionValue);

	FVector2D SwitchDirection = FVector2D::ZeroVector;

	void Input_AbilityInputPressed(FGameplayTag InInputTag);
	void Input_AbilityInputReleased(FGameplayTag InInputTag);
#pragma endregion
public:
	FORCEINLINE UHeroCombatComponent* GetHeroCombatComponent() const { return HeroCombatComponent; }
};
