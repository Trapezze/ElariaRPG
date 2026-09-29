#include "WeaponDataAsset.h"

UWeaponDataAsset::UWeaponDataAsset()
{
    WeaponName = TEXT("None");

    Damage = 0.25f;

    AttackMontage = nullptr;

    EquippedSocketName = TEXT("WeaponSocket");
}