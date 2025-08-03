#pragma once
namespace Offsets
{
    constexpr auto
        State = 0x8C38CC0, //uworld_state
        Key = State + 0x38, //stade + key
        relative_rotation = 0x170,
        ProcessEvent = 0x4B898D0, //Updated (o_process_event, OFFSET_PROCESSEVENT)
        StaticFindObject = 0x4B9E050, //Updated (o_find_object)
        gobj_state = 0x8ABAA80,
        gobj_key = gobj_state + 0x38,
        Pointer = 0x80,
        SkinChanger = 0x360, //Updated (o_skin_changer_1)
        SkinChanger2 = 0xB0, //Updated (o_skin_changer_2)
        SkinChanger3 = 0x80, //Updated (o_skin_changer_3)
        SkinChangerDecrypt = 0x34D9120, //New (o_skin_changer_decrypt)
        StaticLoadObject = 0x4B9EE90, //Updated (o_load_object)
        TriggerVEH = 0x24E8CB0, //Updated (o_trigger_veh)
        bone_matrix = 0x6660D60, //Updated (o_bone_matrix)
        PlayerCameraManager = 0x478, //aPlayerCameraManager
        ChamsOffset = 0x1190,
        portrait_map = 0x1150, //UCharacterPortraitMinimapComponent_C
        character_map = portrait_map + 0x8, //UCharacterCharacterMinimapComponent_C
        Inventory = 0x9a0, //struct UAresInventory* Inventory
        get_spread_values_fn = 0x3498C30, //Updated (o_get_spread_values)
        get_spread_angles_fn = 0x3F73A50, //Updated (o_get_spread_angles)
        get_firing_location_and_direction_fn = 0x3BF2000, //Updated (o_get_firing_location)
        to_vector_and_normalize_fn = 0x48962B0, //Updated (o_to_vector_and_normalize)
        to_angle_and_normalize_fn = 0x4892860, //Updated (o_to_angle_and_normalize)
        FiringStateComp = 0x1010,
        StabilityComponent = 0x418,
        CurrentEquippable = 0x240, //struct AAresEquippable* CurrentEquippable
        // Memory / Decryption
        fmemory_malloc = 0x48151F0, //New (o_fmemory_malloc)
        free_memory = 0x69ABDD, //New (o_free_memory)
        decrypt_wide = 0x4914100, //New (o_decrypt_wide)
        decrypt_non_wide = 0x4914090, //New (o_decrypt_non_wide)
        // Gameplay / Mechanics
        play_finisher_effect = 0x34122A0, //New (o_play_finisher_effect)
        input_key = 0x6D0BE80, //New (o_input_key)
        line_of_sight = 0x6353B02, //New (o_line_of_sight)
        // Drawing / Rendering
        k2_draw_text = 0x459E57C, //New (o_k2_draw_text)
        k2_draw_text_alt = 0x6D0F5B0, //New (o_k2_draw_text_alt)
        k2_draw_line = 0x6DE70E9, //New (o_k2_draw_line)
        k2_draw_box = 0x6D0ED60, //New (o_k2_draw_box)
        make_render_dirty = 0x660FAB7, //New (o_make_render_dirty)
        set_ares_outline_mode = 0x660FA90, //New (o_set_ares_outline_mode)
        set_outline_colors = 0x3639E89, //New (o_set_outline_colors)
        enemy_color = 0x5384EE9, //New (o_enemy_color)
        ally_color = 0x5384EE2, //New (o_ally_color)
        // Actor / Object Handling
        get_actor_bounds = 0x2B349CD, //New (o_get_actor_bounds)
        project_world_screen = 0x3DF19F4, //New (o_project_world_screen)
        get_view_point = 0x68C6070, //New (o_get_view_point)
        // Core Engine
        GObjects = 0x0, //New (OFFSET_GOBJECTS)
        AppendString = 0x4913430, //New (OFFSET_APPENDSTRING)
        GNames = 0x0, //New (OFFSET_GNAMES)
        GWorld = 0x0, //New (OFFSET_GWORLD)
        ProcessEventIndex = 0x4a; //New (INDEX_PROCESSEVENT)
}