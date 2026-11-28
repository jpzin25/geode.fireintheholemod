#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(FireMenuLayer, MenuLayer) {
	struct Fields {
		CCLabelBMFont* m_counterLabel = nullptr;
	};

	bool init() {
		if (!MenuLayer::init()) return false;

		auto winSize = CCDirector::get()->getWinSize();

		// Default position (top-right area) in case the daily chest can't be found.
		CCPoint pos = { winSize.width - 60.f, winSize.height - 70.f };

		// Try to find the daily chest button (Geode node IDs).
		CCNode* chest = nullptr;
		if (auto rightMenu = this->getChildByID("right-side-menu")) {
			chest = rightMenu->getChildByID("daily-chest-button");
		}
		if (!chest) chest = this->getChildByIDRecursive("daily-chest-button");

		if (chest && chest->getParent()) {
			auto world = chest->getParent()->convertToWorldSpace(chest->getPosition());
			auto local = this->convertToNodeSpace(world);
			// Put our button above the chest.
			pos = { local.x, local.y + chest->getContentSize().height * 0.5f + 30.f };
		}

		// Keep everything inside the screen.
		pos.x = std::clamp(pos.x, 55.f, winSize.width - 55.f);
		pos.y = std::clamp(pos.y, 45.f, winSize.height - 40.f);

		// Button image (resources/fire-in-the-hole.png), falls back to a text button.
		CCNode* btnSpr = CCSprite::create("fire-in-the-hole.png"_spr);
		if (btnSpr) {
			btnSpr->setScale(.17f);
		} else {
			auto fallback = ButtonSprite::create("Fire in the hole!", "bigFont.fnt", "GJ_button_06.png", .6f);
			fallback->setScale(.55f);
			btnSpr = fallback;
		}
		auto btn = CCMenuItemSpriteExtra::create(
			btnSpr, this, menu_selector(FireMenuLayer::onFireInTheHole)
		);
		btn->setID("fire-in-the-hole-button"_spr);

		auto menu = CCMenu::create();
		menu->setID("fire-in-the-hole-menu"_spr);
		menu->setPosition(pos);
		menu->addChild(btn);
		btn->setPosition({ 0.f, 0.f });
		this->addChild(menu, 100);

		// Counter (above the button)
		auto count = Mod::get()->getSavedValue<int64_t>("fire-count", 0);
		auto label = CCLabelBMFont::create(std::to_string(count).c_str(), "goldFont.fnt");
		label->setScale(.7f);
		label->setPosition({ pos.x, pos.y + 30.f });
		label->setID("fire-in-the-hole-counter"_spr);
		this->addChild(label, 100);
		m_fields->m_counterLabel = label;

		return true;
	}

	void onFireInTheHole(CCObject*) {
		auto count = Mod::get()->getSavedValue<int64_t>("fire-count", 0) + 1;
		Mod::get()->setSavedValue<int64_t>("fire-count", count);

		if (m_fields->m_counterLabel) {
			auto label = m_fields->m_counterLabel;
			label->setString(std::to_string(count).c_str());
			label->stopAllActions();
			label->setScale(.7f);
			label->runAction(CCSequence::create(
				CCScaleTo::create(.05f, .95f),
				CCScaleTo::create(.10f, .7f),
				nullptr
			));
		}

		if (Mod::get()->getSettingValue<bool>("play-sound")) {
			FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg");
		}
	}
};
