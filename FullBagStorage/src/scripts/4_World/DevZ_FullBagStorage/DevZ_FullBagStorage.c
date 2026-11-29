// Vanilla only lets a backpack (or any clothing) with things in it go onto a player or into a
// buried stash: it has to be emptied before it fits in a tent, a barrel or a car. This mod lets
// it go into storage loaded, one level deep:
//
//   storage (car, tent, barrel, crate...)  >  loaded bag  >  what a carried bag may hold
//
// - The bag keeps whatever vanilla lets a bag on your back hold, filled cases included (a server
//   can switch those off with AllowFilledContainersInside 0).
// - The storage has to be on the whitelist, and standing in the world (or attached to something
//   that is, like a barrel on a rack): not carried, and not itself inside another container.
// - Nothing can be put into a bag while it is stored (vanilla's own rule, left alone), so what
//   was checked when it went in stays true. Take the bag out to use what's in it.
// - A storage holding a loaded bag can't be put inside another container.
class DevZ_FullBagStorage
{
	protected static ref InventoryLocation s_Location = new InventoryLocation();

	// May this bag, with things in it, go into this storage's cargo?
	static bool CanStoreLoaded(EntityAI bag, EntityAI storage)
	{
		if (!storage || storage.IsMan() || storage.IsClothing())
			return false;

		DevZ_FullBagStorageConfig cfg = DevZ_FullBagStorageConfig.Get();
		if (!cfg.Enabled)
			return false;
		if (!cfg.IsStorage(storage) || cfg.IsBlockedBag(bag))
			return false;
		if (!IsPlaced(storage))
			return false;
		if (!cfg.AllowFilledContainersInside && HoldsFilledItem(bag))
			return false;

		return true;
	}

	// True if the storage stands in the world, or is attached to something that does (a barrel on
	// a rack, a crate on a vehicle's slot). False if a player carries it or it sits in a cargo.
	static bool IsPlaced(EntityAI storage)
	{
		EntityAI entity = storage;
		while (entity)
		{
			EntityAI parent = entity.GetHierarchyParent();
			if (!parent)
				return true;
			if (parent.IsMan())
				return false;
			if (!entity.GetInventory().GetCurrentInventoryLocation(s_Location))
				return false;
			if (s_Location.GetType() != InventoryLocationType.ATTACHMENT)
				return false;
			entity = parent;
		}
		return true;
	}

	// True if anything in (or attached to) the bag has things in it itself: a filled protector
	// case, ammo box, first aid kit...
	static bool HoldsFilledItem(EntityAI bag)
	{
		GameInventory inventory = bag.GetInventory();
		if (!inventory)
			return false;

		CargoBase cargo = inventory.GetCargo();
		if (cargo)
		{
			for (int i = 0; i < cargo.GetItemCount(); i++)
			{
				if (HasCargoItems(cargo.GetItem(i)))
					return true;
			}
		}
		for (int j = 0; j < inventory.AttachmentCount(); j++)
		{
			if (HasCargoItems(inventory.GetAttachmentFromIndex(j)))
				return true;
		}
		return false;
	}

	// True if a loaded bag is stored in this item's cargo
	static bool HoldsLoadedBag(EntityAI storage)
	{
		GameInventory inventory = storage.GetInventory();
		if (!inventory)
			return false;
		CargoBase cargo = inventory.GetCargo();
		if (!cargo)
			return false;

		for (int i = 0; i < cargo.GetItemCount(); i++)
		{
			EntityAI item = cargo.GetItem(i);
			if (item && item.IsClothing() && HasCargoItems(item))
				return true;
		}
		return false;
	}

	protected static bool HasCargoItems(EntityAI item)
	{
		if (!item || !item.GetInventory())
			return false;
		CargoBase cargo = item.GetInventory().GetCargo();
		return cargo && cargo.GetItemCount() > 0;
	}
}

modded class Clothing
{
	// Vanilla says no to a loaded bag going into anything but a player or a buried stash; ask the
	// mod's rules before giving up
	override bool CanPutInCargoClothingConditions(EntityAI parent)
	{
		if (super.CanPutInCargoClothingConditions(parent))
			return true;

		return DevZ_FullBagStorage.CanStoreLoaded(this, parent);
	}

	// Loading the world after a restart: vanilla throws away the contents of a bag that isn't on
	// a player or in a stash. A bag saved inside a storage keeps its contents, whatever the
	// settings say now, so changing a list never deletes anyone's loot.
	override bool CanLoadItemIntoCargoClothingConditions(EntityAI item)
	{
		if (super.CanLoadItemIntoCargoClothingConditions(item))
			return true;

		return GetHierarchyParent() != null;
	}
}

modded class ItemBase
{
	// One level only: a barrel or crate with a loaded bag in it can't go into another container
	// (a car's cargo, for example). It can still be carried in the hands and placed.
	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		if (parent && DevZ_FullBagStorage.HoldsLoadedBag(this))
			return false;

		return true;
	}
}
