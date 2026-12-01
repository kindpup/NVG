//------------------------------------------------------------------------------------------------
// ACM_ThermalPlatformFix.c
// Console-only smoothing for ACM thermal materials (2026-11-26).
//
// On Xbox/PlayStation the thermal image in ACM's devices showed heavy per-pixel speckle, which
// the full-resolution palettes (Thermal WH/Flir/Green/Orange) pass straight through. Before a
// thermal material is applied on a console, this downsamples it with blur and adds a little
// temporal smoothing. PC is untouched: nothing runs there, so the PC look stays exactly as is.
//
// Runtime Material.SetParam is the same lever as the working clear-sky fix (ACM_ThermalClouds).
// Materials are local to this client.
//------------------------------------------------------------------------------------------------
class ACM_ThermalPlatformFix
{
	// ThermalImagingEffect DownsizeMethod dropdown: Simple = 0, Blur = 1.
	protected static const int DOWNSIZE_METHOD_BLUR = 1;
	protected static const int CONSOLE_DOWNSIZE_PERCENT = 50;
	protected static const float CONSOLE_BLUR_AMOUNT = 1.0;
	protected static const float CONSOLE_GHOSTING_AMOUNT = 0.5;

	protected static ref set<ResourceName> s_aPrepared = new set<ResourceName>();
	protected static bool s_bLogged;

	//------------------------------------------------------------------------------------------------
	//! Call right before SetCameraPostProcessEffect(..., ThermalImaging, material).
	static void Prepare(ResourceName material)
	{
		if (material.IsEmpty() || SCR_SystemHelper.IsPC())
			return;

		if (s_aPrepared.Contains(material))
			return;

		Material mat = Material.GetOrLoadMaterial(material, 0);
		if (!mat)
			return;

		bool ok = mat.SetParam("DownsizeMethod", DOWNSIZE_METHOD_BLUR);
		ok = mat.SetParam("DownsizePercent", CONSOLE_DOWNSIZE_PERCENT) && ok;
		ok = mat.SetParam("BlurAmount", CONSOLE_BLUR_AMOUNT) && ok;
		ok = mat.SetParam("GhostingAmount", CONSOLE_GHOSTING_AMOUNT) && ok;

		s_aPrepared.Insert(material);

		if (!s_bLogged)
		{
			s_bLogged = true;
			Print("[ACM Thermal] Console thermal smoothing on (platform " + typename.EnumToString(EPlatform, System.GetPlatform()) + ").", LogLevel.NORMAL);
		}

		if (!ok)
			Print("[ACM Thermal] Console thermal smoothing: some parameters were not accepted by " + material, LogLevel.WARNING);
	}
}
