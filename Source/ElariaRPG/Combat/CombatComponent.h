#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

class ACharacter;
class AWeaponBase;
class UWeaponDataAsset;

UCLASS(ClassGroup = (Combat), meta = (BlueprintSpawnableComponent))
class ELARIARPG_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UCombatComponent();

	virtual void GetLifetimeReplicatedProps(
		TArray<FLifetimeProperty>& OutLifetimeProps
	) const override;

	// Позже сюда перенесём атаку.
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Attack();

	// Экипировка оружия через Data Asset.
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void EquipWeapon(UWeaponDataAsset* WeaponData);

	AWeaponBase* GetEquippedWeapon() const
	{
		return EquippedWeapon;
	}


protected:

	virtual void BeginPlay() override;

	// Character, которому принадлежит этот компонент.
	UPROPERTY()
	ACharacter* OwnerCharacter;

	// Текущее оружие.
	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category = "Combat")
	AWeaponBase* EquippedWeapon;

	// Оружие, которое можно выдать при старте.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	UWeaponDataAsset* DefaultWeaponData;

	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category = "Combat")
	AWeaponBase* EquippedWeapon;

	UPROPERTY()
	UWeaponDataAsset* EquippedWeaponData;


private:

	bool bAttackInProgress;
};