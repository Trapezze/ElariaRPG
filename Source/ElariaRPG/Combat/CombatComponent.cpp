#include "CombatComponent.h"

#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"

#include "WeaponDataAsset.h"
#include "WeaponBase.h"
#include "AttackTraceComponent.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	SetIsReplicatedByDefault(true);

	OwnerCharacter = nullptr;
	EquippedWeapon = nullptr;
	DefaultWeaponData = nullptr;

	bAttackInProgress = false;
}

void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());

	if (!OwnerCharacter)
	{
		UE_LOG(
			LogTemp,
			Error,
			TEXT("CombatComponent: Owner is not ACharacter!")
		);

		return;
	}

	UE_LOG(
		LogTemp,
		Log,
		TEXT("CombatComponent initialized for %s"),
		*OwnerCharacter->GetName()
	);
}

void UCombatComponent::Attack()
{
	// Пока заглушка.
	// Следующим шагом перенесём сюда существующую Attack-логику.

	UE_LOG(
		LogTemp,
		Log,
		TEXT("CombatComponent::Attack")
	);
}

void UCombatComponent::EquipWeapon(UWeaponDataAsset* WeaponData)
{
	if (!WeaponData)
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("CombatComponent::EquipWeapon - WeaponData is null")
		);

		return;
	}

	// Реальную экипировку реализуем после первой успешной компиляции.

	UE_LOG(
		LogTemp,
		Log,
		TEXT("CombatComponent::EquipWeapon called")
	);
}

void UCombatComponent::GetLifetimeReplicatedProps(
	TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(
		UCombatComponent,
		EquippedWeapon
	);
}