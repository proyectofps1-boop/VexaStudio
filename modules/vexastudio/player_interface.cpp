/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#include "player_interface.h"

#include "scene/gui/label.h"
#include "scene/gui/progress_bar.h"

void PlayerInterface::set_health(float p_health) {
	health = CLAMP(p_health, 0.0, max_health);
	_update_display();
	emit_signal("health_changed", health, max_health);
}

float PlayerInterface::get_health() const {
	return health;
}

void PlayerInterface::set_max_health(float p_max_health) {
	max_health = MAX(1.0, p_max_health);
	health = MIN(health, max_health);
	_update_display();
}

float PlayerInterface::get_max_health() const {
	return max_health;
}

void PlayerInterface::set_stamina(float p_stamina) {
	stamina = CLAMP(p_stamina, 0.0, max_stamina);
	_update_display();
	emit_signal("stamina_changed", stamina, max_stamina);
}

float PlayerInterface::get_stamina() const {
	return stamina;
}

void PlayerInterface::set_max_stamina(float p_max_stamina) {
	max_stamina = MAX(1.0, p_max_stamina);
	stamina = MIN(stamina, max_stamina);
	_update_display();
}

float PlayerInterface::get_max_stamina() const {
	return max_stamina;
}

void PlayerInterface::set_ammunition(int p_ammunition) {
	ammunition = p_ammunition;
	_update_display();
}

int PlayerInterface::get_ammunition() const {
	return ammunition;
}

void PlayerInterface::set_crosshair_enabled(bool p_enabled) {
	crosshair_enabled = p_enabled;
	crosshair->set_visible(crosshair_enabled);
}

bool PlayerInterface::is_crosshair_enabled() const {
	return crosshair_enabled;
}

void PlayerInterface::_update_display() {
	health_bar->set_max(max_health);
	health_bar->set_value(health);
	health_label->set_text(vformat("Vida: %s / %s", String::num(health), String::num(max_health)));
	stamina_bar->set_max(max_stamina);
	stamina_bar->set_value(stamina);
	stamina_label->set_text(vformat("Energia: %s / %s", String::num(stamina), String::num(max_stamina)));
	ammunition_label->set_text(ammunition < 0 ? "Munici\xC3\xB3n: Infinita" : vformat("Munici\xC3\xB3n: %d", ammunition));
}

void PlayerInterface::_configure_layout() {
	set_anchor(MARGIN_RIGHT, 1.0);
	set_anchor(MARGIN_BOTTOM, 1.0);

	health_label->set_margin(MARGIN_LEFT, 24);
	health_label->set_margin(MARGIN_TOP, 20);
	health_label->set_margin(MARGIN_RIGHT, 284);
	health_label->set_margin(MARGIN_BOTTOM, 42);

	health_bar->set_margin(MARGIN_LEFT, 24);
	health_bar->set_margin(MARGIN_TOP, 44);
	health_bar->set_margin(MARGIN_RIGHT, 284);
	health_bar->set_margin(MARGIN_BOTTOM, 64);

	stamina_label->set_margin(MARGIN_LEFT, 24);
	stamina_label->set_margin(MARGIN_TOP, 72);
	stamina_label->set_margin(MARGIN_RIGHT, 284);
	stamina_label->set_margin(MARGIN_BOTTOM, 94);

	stamina_bar->set_margin(MARGIN_LEFT, 24);
	stamina_bar->set_margin(MARGIN_TOP, 96);
	stamina_bar->set_margin(MARGIN_RIGHT, 284);
	stamina_bar->set_margin(MARGIN_BOTTOM, 116);

	ammunition_label->set_anchor(MARGIN_LEFT, 1.0);
	ammunition_label->set_anchor(MARGIN_RIGHT, 1.0);
	ammunition_label->set_anchor(MARGIN_TOP, 1.0);
	ammunition_label->set_anchor(MARGIN_BOTTOM, 1.0);
	ammunition_label->set_margin(MARGIN_LEFT, -204);
	ammunition_label->set_margin(MARGIN_RIGHT, -24);
	ammunition_label->set_margin(MARGIN_TOP, -52);
	ammunition_label->set_margin(MARGIN_BOTTOM, -24);

	crosshair->set_anchor(MARGIN_LEFT, 0.5);
	crosshair->set_anchor(MARGIN_RIGHT, 0.5);
	crosshair->set_anchor(MARGIN_TOP, 0.5);
	crosshair->set_anchor(MARGIN_BOTTOM, 0.5);
	crosshair->set_margin(MARGIN_LEFT, -10);
	crosshair->set_margin(MARGIN_RIGHT, 10);
	crosshair->set_margin(MARGIN_TOP, -10);
	crosshair->set_margin(MARGIN_BOTTOM, 10);
}

void PlayerInterface::_notification(int p_what) {
	Control::_notification(p_what);
	if (p_what == NOTIFICATION_ENTER_TREE) {
		_configure_layout();
	}
}

void PlayerInterface::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_health", "health"), &PlayerInterface::set_health);
	ClassDB::bind_method(D_METHOD("get_health"), &PlayerInterface::get_health);
	ClassDB::bind_method(D_METHOD("set_max_health", "max_health"), &PlayerInterface::set_max_health);
	ClassDB::bind_method(D_METHOD("get_max_health"), &PlayerInterface::get_max_health);
	ClassDB::bind_method(D_METHOD("set_stamina", "stamina"), &PlayerInterface::set_stamina);
	ClassDB::bind_method(D_METHOD("get_stamina"), &PlayerInterface::get_stamina);
	ClassDB::bind_method(D_METHOD("set_max_stamina", "max_stamina"), &PlayerInterface::set_max_stamina);
	ClassDB::bind_method(D_METHOD("get_max_stamina"), &PlayerInterface::get_max_stamina);
	ClassDB::bind_method(D_METHOD("set_ammunition", "ammunition"), &PlayerInterface::set_ammunition);
	ClassDB::bind_method(D_METHOD("get_ammunition"), &PlayerInterface::get_ammunition);
	ClassDB::bind_method(D_METHOD("set_crosshair_enabled", "enabled"), &PlayerInterface::set_crosshair_enabled);
	ClassDB::bind_method(D_METHOD("is_crosshair_enabled"), &PlayerInterface::is_crosshair_enabled);

	ADD_PROPERTY(PropertyInfo(Variant::REAL, "health", PROPERTY_HINT_RANGE, "0,1000,0.1"), "set_health", "get_health");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "max_health", PROPERTY_HINT_RANGE, "1,1000,0.1"), "set_max_health", "get_max_health");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "stamina", PROPERTY_HINT_RANGE, "0,1000,0.1"), "set_stamina", "get_stamina");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "max_stamina", PROPERTY_HINT_RANGE, "1,1000,0.1"), "set_max_stamina", "get_max_stamina");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ammunition"), "set_ammunition", "get_ammunition");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "crosshair_enabled"), "set_crosshair_enabled", "is_crosshair_enabled");

	ADD_SIGNAL(MethodInfo("health_changed", PropertyInfo(Variant::REAL, "health"), PropertyInfo(Variant::REAL, "max_health")));
	ADD_SIGNAL(MethodInfo("stamina_changed", PropertyInfo(Variant::REAL, "stamina"), PropertyInfo(Variant::REAL, "max_stamina")));
}

PlayerInterface::PlayerInterface() {
	health = 100.0;
	max_health = 100.0;
	stamina = 100.0;
	max_stamina = 100.0;
	ammunition = 30;
	crosshair_enabled = true;

	health_label = memnew(Label);
	health_label->set_name("HealthLabel");
	add_child(health_label);

	health_bar = memnew(ProgressBar);
	health_bar->set_name("HealthBar");
	add_child(health_bar);

	stamina_label = memnew(Label);
	stamina_label->set_name("StaminaLabel");
	add_child(stamina_label);

	stamina_bar = memnew(ProgressBar);
	stamina_bar->set_name("StaminaBar");
	add_child(stamina_bar);

	ammunition_label = memnew(Label);
	ammunition_label->set_name("AmmunitionLabel");
	add_child(ammunition_label);

	crosshair = memnew(Label);
	crosshair->set_name("Crosshair");
	crosshair->set_text("+");
	crosshair->set_align(Label::ALIGN_CENTER);
	add_child(crosshair);

	_update_display();
}
