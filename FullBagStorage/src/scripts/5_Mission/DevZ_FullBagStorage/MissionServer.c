// The server sends its settings to each player as they connect (and again when they respawn),
// so the player's inventory screen follows the same lists as the server.
modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();

		// Reads the settings at start-up, which also writes the file on a first start
		DevZ_FullBagStorageConfig.Get();
	}

	override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
	{
		super.InvokeOnConnect(player, identity);

		DevZ_FullBagStorageConfig.Get().SendTo(identity);
	}
}
