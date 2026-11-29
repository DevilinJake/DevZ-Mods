class CfgPatches
{
	class DevZ_FullBagStorage
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Scripts"};
	};
};

class CfgMods
{
	class DevZ_FullBagStorage
	{
		dir = "DevZ_FullBagStorage";
		name = "DevZ Full Bag Storage";
		author = "DevilinJake";
		type = "mod";
		dependencies[] = {"Game", "World", "Mission"};

		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {"DevZ_FullBagStorage/scripts/3_Game"};
			};
			class worldScriptModule
			{
				value = "";
				files[] = {"DevZ_FullBagStorage/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"DevZ_FullBagStorage/scripts/5_Mission"};
			};
		};
	};
};
