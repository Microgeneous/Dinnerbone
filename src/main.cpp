#include "Geode/loader/SettingV3.hpp"
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

struct Settings {

	bool m_enabled;
	bool m_cube;
	bool m_ship;
	bool m_ufo;
	bool m_ball;
	bool m_wave;
	bool m_robot;
	bool m_spider;
	bool m_swing;
	bool m_vanillaOnly;
	bool m_shouldMirrorHorizontally;
	bool m_shouldMirrorVertically;
	float m_rotationModifier;

	void loadSettings() {
		m_enabled = Mod::get()->getSettingValue<bool>("toggle");
		m_cube = Mod::get()->getSettingValue<bool>("cube-enable");
		m_ship = Mod::get()->getSettingValue<bool>("ship-enable");
		m_ufo = Mod::get()->getSettingValue<bool>("ufo-enable");
		m_ball = Mod::get()->getSettingValue<bool>("ball-enable");
		m_wave = Mod::get()->getSettingValue<bool>("wave-enable");
		m_robot = Mod::get()->getSettingValue<bool>("robot-enable");
		m_spider = Mod::get()->getSettingValue<bool>("spider-enable");
		m_swing = Mod::get()->getSettingValue<bool>("swing-enable");
		m_vanillaOnly = Mod::get()->getSettingValue<bool>("vanilla-only");
		m_shouldMirrorHorizontally = Mod::get()->getSettingValue<bool>("horizontal-mirror");
		m_shouldMirrorVertically = Mod::get()->getSettingValue<bool>("vertical-mirror");
		m_rotationModifier = Mod::get()->getSettingValue<float>("rotation-modifier");
	}

	static Settings& get() {
		static Settings settings;
		return settings;
	};

};

$on_mod(Loaded) {
	Settings::get().loadSettings();
	
	listenForAllSettingChanges([](std::string_view key, std::shared_ptr<SettingV3> setting) {
		Settings::get().loadSettings();
	});
}

class $modify(MyPlayerObject, PlayerObject) {

	void update(float dt) {
		PlayerObject::update(dt);
		if (!this->m_mainLayer) return;

		const Settings& settings = Settings::get();
		if (!settings.m_enabled) return;

		if (settings.m_vanillaOnly && !this->isVanillaPlayer()) return;

		if (!settings.m_cube && this->isInNormalMode()) return;
		if (!settings.m_ship && this->m_isShip) return;
		if (!settings.m_ufo && this->m_isBird) return;
		if (!settings.m_ball && this->m_isBall) return;
		if (!settings.m_wave && this->m_isDart) return;
		if (!settings.m_robot && this->m_isRobot) return;
		if (!settings.m_spider && this->m_isSpider) return;
		if (!settings.m_swing && this->m_isSwing) return;

		const int mod = (this->m_isUpsideDown ? 1 : -1) * (this->m_isSideways ? -1 : 1);
		const float rot = this->m_isSideways ? -90.f : 0.f;

		if (settings.m_shouldMirrorVertically) this->m_mainLayer->setScaleY(m_isSwing ? -1 : mod);
		if (settings.m_shouldMirrorHorizontally) this->m_mainLayer->setScaleX(-1);

		const float currRot = this->getRotation();
		this->m_mainLayer->setRotation((-1.f * currRot) + (settings.m_rotationModifier * currRot) + rot);
	}
};