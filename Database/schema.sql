CREATE TABLE IF NOT EXISTS user (
    id_user INTEGER PRIMARY KEY AUTOINCREMENT,
    ds_username VARCHAR,
    ds_password VARCHAR
);

CREATE TABLE IF NOT EXISTS 'character' (
    id_character INTEGER PRIMARY KEY AUTOINCREMENT,
    id_user INTEGER NOT NULL,
    ds_name VARCHAR(20) NOT NULL,
    id_hub TEXT NOT NULL DEFAULT '',
    id_body TEXT NOT NULL DEFAULT '',
    id_skin_tone TEXT NOT NULL DEFAULT '',
    id_face TEXT NOT NULL DEFAULT '',
    id_ears TEXT NOT NULL DEFAULT '',
    id_nose TEXT NOT NULL DEFAULT '',
    id_eyes TEXT NOT NULL DEFAULT '',
    id_eye_color TEXT NOT NULL DEFAULT '',
    id_mouth TEXT NOT NULL DEFAULT '',
    id_hair TEXT NOT NULL DEFAULT '',
    id_hair_color TEXT NOT NULL DEFAULT '',
    id_beard TEXT NOT NULL DEFAULT '',

    FOREIGN KEY (id_user) REFERENCES user(id_user) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_currency (
    id_character INTEGER NOT NULL,
    id_currency TEXT NOT NULL,
    amount INTEGER NOT NULL DEFAULT 0,

    PRIMARY KEY (id_character, id_currency),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_equipment (
    id_character INTEGER PRIMARY KEY,
    helmet_item_id TEXT DEFAULT NULL,
    armor_item_id TEXT DEFAULT NULL,
    leg_item_id TEXT DEFAULT NULL,
    boot_item_id TEXT DEFAULT NULL,
    weapon_item_id TEXT DEFAULT NULL,
    offhand_item_id TEXT DEFAULT NULL,
    amulet_item_id TEXT DEFAULT NULL,
    ring_item_id TEXT DEFAULT NULL,

    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_hub (
    id_character INTEGER NOT NULL,
    id_hub TEXT NOT NULL,
    stage_level INTEGER NOT NULL DEFAULT 1,
    completed BOOLEAN DEFAULT 0,
    unlocked BOOLEAN DEFAULT 0,

    PRIMARY KEY (id_character, id_hub),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_inventory (
    id_character INTEGER NOT NULL,
    id_item TEXT NOT NULL,
    amount INTEGER DEFAULT 0,

    PRIMARY KEY (id_character, id_item),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_belt (
    id_character INTEGER NOT NULL,
    nr_slot INTEGER NOT NULL,
    id_item TEXT NOT NULL,

    PRIMARY KEY (id_character, nr_slot),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_objective (
    id_character INTEGER NOT NULL,
    id_hub TEXT NOT NULL,
    position INTEGER NOT NULL,
    current_amount INTEGER NOT NULL DEFAULT 0,

    PRIMARY KEY (id_character, id_hub, position),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_progression (
    id_character INTEGER PRIMARY KEY,
    'level' INTEGER NOT NULL DEFAULT 0,
    experience INTEGER NOT NULL DEFAULT 0,

    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_skill_nodes (
    id_character INTEGER NOT NULL,
    id_skill TEXT NOT NULL,
    id_node TEXT NOT NULL,
    nr_rank INTEGER NOT NULL DEFAULT 0,

    PRIMARY KEY (id_character, id_skill, id_node),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_skills (
    id_character INTEGER NOT NULL,
    id_skill TEXT NOT NULL,
    experience INTEGER DEFAULT 0,
    level INTEGER DEFAULT 0,

    PRIMARY KEY (id_character, id_skill),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_spells (
    id_character INTEGER NOT NULL,
    id_spell TEXT NOT NULL,

    PRIMARY KEY (id_character, id_spell),
    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS character_vitals (
    id_character INTEGER PRIMARY KEY,
    health NUMERIC DEFAULT 0.0,
    max_health NUMERIC DEFAULT 0.0,
    mana NUMERIC DEFAULT 0.0,
    max_mana NUMERIC DEFAULT 0.0,
    stamina NUMERIC DEFAULT 0.0,
    max_stamina NUMERIC DEFAULT 0.0,

    FOREIGN KEY (id_character) REFERENCES 'character'(id_character) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS hub_stock (
    id_hub TEXT NOT NULL,
    id_item TEXT NOT NULL,
    amount INTEGER NOT NULL DEFAULT 0,

    PRIMARY KEY (id_hub, id_item)
);

CREATE TABLE IF NOT EXISTS hub_treasury (
    id_hub TEXT NOT NULL,
    id_currency TEXT NOT NULL,
    amount INTEGER NOT NULL DEFAULT 0,
    total_received INTEGER NOT NULL DEFAULT 0,
    total_paid INTEGER NOT NULL DEFAULT 0,

    PRIMARY KEY (id_hub, id_currency)
);
