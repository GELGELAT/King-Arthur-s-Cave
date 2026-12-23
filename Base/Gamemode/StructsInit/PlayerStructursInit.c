#include "PlayerStructursInitAPI.h"
#include "AllocatorAPI.h"
#include "PlayerStruct.h"

Player* create_player(int start_posX,int start_posY)
{
    Allocator* alloc = create_alloc(sizeof(Player)+sizeof(PlayerExp)+sizeof(PlayerCoins)+sizeof(PlayerEquipmentTier)+sizeof(PlayerCharacteristics)
+sizeof(PlayerStats)+sizeof(PlayerTilesPos)+sizeof(PlayerPixelsPos)+sizeof(PlayerPos)+sizeof(PlayerCurrentAnimations)+sizeof(Animation*)
+sizeof(PlayerCurrentEquipmentAnimations)+sizeof(Animation*)+sizeof(PlayerAnimations)+sizeof(PlayerActionAnimations)+sizeof(PlayerEquipmentAnimations)+
sizeof(PlayerHeadAnimations)+sizeof(PlayerEquipmentOffsetPos)+sizeof(HeadOffsetPos )+sizeof(ArmorOffsetPos  )+sizeof(HelmetOffsetPos  )+sizeof(SwordOffsetPos  )+
sizeof(Animation*)+sizeof(Animation*)+sizeof(Animation*));
    Player* player = alloc_alloc(alloc,sizeof(Player));
    player->alloc=alloc;
    player->action_manager=0;
    PlayerExp* player_exp = alloc_alloc(alloc,sizeof(PlayerExp));
    player_exp->experience_points = 0;
    player_exp->level = 0;
    PlayerCoins* player_coins = alloc_alloc(alloc,sizeof(PlayerCoins));
    player_coins->coins = 0;
    PlayerEquipmentTier* player_equipment_tier = alloc_alloc(alloc,sizeof(PlayerEquipmentTier));
    player_equipment_tier->armor_tier = 0;
    player_equipment_tier->HELMET_tier = 0;
    player_equipment_tier->sword_tier = 0;
    PlayerCharacteristics* player_characteristics = alloc_alloc(alloc,sizeof(PlayerCharacteristics));
    player_characteristics->defense = 0;
    player_characteristics->heal_points = 100;
    player_characteristics->max_physical_damage = 100;
    player_characteristics->min_physical_damage = 50;
    PlayerStats* player_stats = alloc_alloc(alloc,sizeof(PlayerStats));
    player_stats->player_characteristics =player_characteristics;
    player_stats->player_coins =player_coins;
    player_stats->player_equipment_tier = player_equipment_tier;
    player_stats->player_exp = player_exp;
    PlayerTilesPos* player_tiles_pos = alloc_alloc(alloc,sizeof(PlayerTilesPos));
    player_tiles_pos->pos_tiles = (Vector2){-1,-1};
    PlayerPixelsPos* player_pixels_pos = alloc_alloc(alloc,sizeof(PlayerPixelsPos));
    player_pixels_pos->pos_pixels = (Vector2){-1,-1};
    PlayerPos* player_pos = alloc_alloc(alloc,sizeof(PlayerPos));
    player_pos->position_pixels =player_pixels_pos;
    player_pos->position_tiles = player_tiles_pos;

    player->player_stats = player_stats;
    player->player_pos = player_pos;
    PlayerCurrentAnimations * current_animations = alloc_alloc(alloc,sizeof(PlayerCurrentAnimations));
    player->current_animations = current_animations;
    player->current_animations->current_anim = alloc_alloc(alloc,sizeof(Animation*));
    PlayerCurrentEquipmentAnimations * current_equipment_anim = alloc_alloc(alloc,sizeof(PlayerCurrentEquipmentAnimations));
    player->current_animations->current_equipment_anim = current_equipment_anim;
    player->current_animations->current_head_anim=alloc_alloc(alloc,sizeof(Animation*));
    PlayerAnimations * player_anim = alloc_alloc(alloc,sizeof(PlayerAnimations));
    player->player_anim=player_anim;
    PlayerActionAnimations * player_action_animation = alloc_alloc(alloc,sizeof(PlayerActionAnimations));
    player->player_anim->player_action_animation =player_action_animation;
    PlayerEquipmentAnimations * player_equipment_animation = alloc_alloc(alloc,sizeof(PlayerEquipmentAnimations));
    player->player_anim->player_equipment_animation=player_equipment_animation;
    PlayerHeadAnimations * player_head_animation = alloc_alloc(alloc,sizeof(PlayerHeadAnimations));
    player->player_anim->player_head_animation=player_head_animation;
    PlayerEquipmentOffsetPos * equipment_pos = alloc_alloc(alloc,sizeof(PlayerEquipmentOffsetPos));
    player->player_pos->equipment_pos=equipment_pos;
    HeadOffsetPos  * head_pos = alloc_alloc(alloc,sizeof(HeadOffsetPos ));
    player->player_pos->head_pos=head_pos;
    ArmorOffsetPos   * armor_pos = alloc_alloc(alloc,sizeof(ArmorOffsetPos  ));
    player->player_pos->equipment_pos->armor_pos=armor_pos;
    HelmetOffsetPos   * helmet_pos = alloc_alloc(alloc,sizeof(HelmetOffsetPos  ));
    player->player_pos->equipment_pos->helmet_pos=helmet_pos;
    SwordOffsetPos   * sword_pos = alloc_alloc(alloc,sizeof(SwordOffsetPos  ));
    player->player_pos->equipment_pos->sword_pos=sword_pos;
    
    player->current_animations->current_equipment_anim->current_armor_anim =alloc_alloc(alloc,sizeof(Animation*));
    player->current_animations->current_equipment_anim->current_helmet_anim = alloc_alloc(alloc,sizeof(Animation*));
    player->current_animations->current_equipment_anim->current_sword_anim = alloc_alloc(alloc,sizeof(Animation*));
    player->current_animations->current_equipment_anim->current_armor_anim[0] =NULL;
    player->current_animations->current_equipment_anim->current_helmet_anim[0] = NULL;
    player->current_animations->current_equipment_anim->current_sword_anim[0] =NULL;
    player->current_animations->current_anim[0] = &player->player_anim->player_action_animation->player_breathe_animation;
    player->current_animations->current_head_anim[0] = &player->player_anim->player_head_animation->ordinary_head_animation;
    player->player_anim->player_action_animation->size_x =96;
    player->player_anim->player_action_animation->size_y =96;
    player->player_anim->player_action_animation->alignment_x = 48;
    player->player_anim->player_action_animation->alignment_y = 60;


    return player;
}
