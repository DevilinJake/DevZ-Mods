// Settings, saved to $profile:DevZ_FullBagStorage\Config.json on the server's first start. Edit
// there and restart the server. The server sends them to every player as they connect, because
// the player's own game decides whether the inventory lets a bag be dropped into a storage: both
// sides have to agree, or the move is offered and then refused.

// Picked not to clash with other mods' RPC numbers
const int DEVZ_FULLBAGSTORAGE_RPC = 1514230412;

class DevZ_FullBagStorageConfig
{
	static const string FOLDER = "$profile:DevZ_FullBagStorage\\";
	static const string FILE = FOLDER + "Config.json";
	// Raised when a setting is added whose default doesn't survive loading an older file (lists
	// come back empty), so Upgrade can fill it in
	static const int VERSION = 1;

	// The settings version this file was written for. Don't edit.
	int ConfigVersion = 0;

	int Enabled = 1;

	// Whitelist: where a bag with things in it may be stored. Class names; each one also covers
	// everything built on it (Transport = every car, truck and boat, modded ones included).
	ref TStringArray Storage;
	// Blacklist: storage that never takes a loaded bag, even when the whitelist covers it
	// (for example one tent, or one mod's vehicle).
	ref TStringArray StorageBlocked;
	// Bags and clothing that can never be stored loaded (they still store empty, as in vanilla).
	ref TStringArray BagsBlocked;

	// 1 = a stored bag may hold whatever a bag on your back may hold, filled cases included (a
	// protector case, ammo box, first aid kit, teddy bear... with things inside, and filled pouches
	// attached to a vest). 0 = strict: a stored bag may only hold plain items, so a filled case has
	// to be emptied or taken out first.
	int AllowFilledContainersInside = 1;

	protected static ref DevZ_FullBagStorageConfig s_Instance;
	// Answers per class name, so the lists are only walked once per kind of item
	protected static ref map<string, bool> s_StorageCache = new map<string, bool>();
	protected static ref map<string, bool> s_BagCache = new map<string, bool>();

	void DevZ_FullBagStorageConfig()
	{
		Storage = DefaultStorage();
		StorageBlocked = new TStringArray();
		BagsBlocked = new TStringArray();
	}

	// Vanilla storage: vehicles, tents (and improvised shelters), barrels, sea chests and wooden crates
	static TStringArray DefaultStorage()
	{
		TStringArray list = new TStringArray();
		list.Insert("Transport");
		list.Insert("TentBase");
		list.Insert("DeployableContainer_Base");
		return list;
	}

	// Fills in settings added since the file was written
	protected void Upgrade()
	{
		if (!Storage)
			Storage = DefaultStorage();
		if (!StorageBlocked)
			StorageBlocked = new TStringArray();
		if (!BagsBlocked)
			BagsBlocked = new TStringArray();
		ConfigVersion = VERSION;
	}

	static DevZ_FullBagStorageConfig Get()
	{
		if (!s_Instance)
		{
			s_Instance = new DevZ_FullBagStorageConfig();
			// Only the server (or a single-player game) reads the file. A player's game starts on
			// the defaults and takes the server's settings when they arrive.
			if (g_Game.IsServer())
			{
				if (FileExist(FILE))
				{
					JsonFileLoader<DevZ_FullBagStorageConfig>.JsonLoadFile(FILE, s_Instance);
					s_Instance.Upgrade();
				}
				else
				{
					MakeDirectory(FOLDER);
					s_Instance.ConfigVersion = VERSION;
				}
				// Written back every start, so settings added in an update show up in the file
				JsonFileLoader<DevZ_FullBagStorageConfig>.JsonSaveFile(FILE, s_Instance);
			}
		}
		return s_Instance;
	}

	// Server: send the settings to one player
	void SendTo(PlayerIdentity identity)
	{
		if (!identity)
			return;
		auto data = new Param5<int, int, ref TStringArray, ref TStringArray, ref TStringArray>(Enabled, AllowFilledContainersInside, Storage, StorageBlocked, BagsBlocked);
		g_Game.RPCSingleParam(null, DEVZ_FULLBAGSTORAGE_RPC, data, true, identity);
	}

	// Player's game: take the server's settings
	static void Receive(ParamsReadContext ctx)
	{
		auto data = new Param5<int, int, ref TStringArray, ref TStringArray, ref TStringArray>(1, 0, null, null, null);
		if (!ctx.Read(data))
			return;

		DevZ_FullBagStorageConfig cfg = Get();
		cfg.Enabled = data.param1;
		cfg.AllowFilledContainersInside = data.param2;
		cfg.Storage = data.param3;
		cfg.StorageBlocked = data.param4;
		cfg.BagsBlocked = data.param5;
		cfg.Upgrade();
		s_StorageCache.Clear();
		s_BagCache.Clear();
	}

	// True if the storage is on the whitelist and not on the blacklist
	bool IsStorage(EntityAI storage)
	{
		string type = storage.GetType();
		bool allowed;
		if (!s_StorageCache.Find(type, allowed))
		{
			allowed = IsListed(storage, Storage) && !IsListed(storage, StorageBlocked);
			s_StorageCache.Insert(type, allowed);
		}
		return allowed;
	}

	// True if this bag may never be stored loaded
	bool IsBlockedBag(EntityAI bag)
	{
		string type = bag.GetType();
		bool blocked;
		if (!s_BagCache.Find(type, blocked))
		{
			blocked = IsListed(bag, BagsBlocked);
			s_BagCache.Insert(type, blocked);
		}
		return blocked;
	}

	// A name on a list covers the item itself and everything built on it, whether that name is a
	// config class (most item names) or a script class
	protected bool IsListed(EntityAI entity, TStringArray list)
	{
		foreach (string name : list)
		{
			if (name == "")
				continue;
			if (entity.IsKindOf(name))
				return true;
			typename scriptClass = name.ToType();
			if (scriptClass && entity.IsInherited(scriptClass))
				return true;
		}
		return false;
	}
}

modded class DayZGame
{
	override void OnRPC(PlayerIdentity sender, Object target, int rpc_type, ParamsReadContext ctx)
	{
		// Only a player's game takes settings, and only the server can send to it
		if (rpc_type == DEVZ_FULLBAGSTORAGE_RPC)
		{
			if (!IsDedicatedServer())
				DevZ_FullBagStorageConfig.Receive(ctx);
			return;
		}

		super.OnRPC(sender, target, rpc_type, ctx);
	}
}
