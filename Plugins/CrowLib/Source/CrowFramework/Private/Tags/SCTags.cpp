#include "Tags/SCTags.h"

namespace SC_Input_ActionTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Move, "SC.Input.Action.Move", "Movement");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Look, "SC.Input.Action.Look", "Look");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Jump, "SC.Input.Action.Jump", "Jump");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Sprint, "SC.Input.Action.Sprint", "Sprint");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Crouch, "SC.Input.Action.Crouch", "Crouch");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_PrimaryInteraction, "SC.Input.Action.PrimaryInteraction", "Primary Interaction");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_SecondaryInteraction, "SC.Input.Action.SecondaryInteraction", "Secondary Interaction");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_TertiaryInteraction, "SC.Input.Action.TertiaryInteraction", "Tertiary Interaction");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Attack, "SC.Input.Action.Attack", "Attack");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Aim, "SC.Input.Action.Aim", "Aim");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Reload, "SC.Input.Action.Reload", "Reload");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Dash, "SC.Input.Action.Dash", "Dash");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Prone, "SC.Input.Action.Prone", "Prone");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Slide, "SC.Input.Action.Slide", "Slide");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_ToggleMap, "SC.Input.Action.ToggleMap", "Toggle Map");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Ping, "SC.Input.Action.Ping", "Ping");
}

namespace SC_Input_ContextTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Context_DefaultGameplay, "SC.Input.Context.DefaultGameplay", "Default Gameplay Context");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Context_PauseMenu, "SC.Input.Context.PauseMenu", "Pause Menu Context");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Context_Inventory, "SC.Input.Context.Inventory", "Inventory Context");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Context_Vehicle, "SC.Input.Context.Vehicle", "Vehicle Context");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Context_Map, "SC.Input.Context.Map", "Map Context");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Context_Spectator, "SC.Input.Context.Spectator", "Spectator Context");
}