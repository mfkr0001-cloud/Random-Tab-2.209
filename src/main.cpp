#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include "RandomLayer.hpp"

using namespace geode::prelude;

class $modify(MyLevelSearchLayer, LevelSearchLayer) {
	
	bool init(int type) {
		if (!LevelSearchLayer::init(type)) return false;
		if (type) return true;

		auto winSize = CCDirector::get()->getWinSize();

		auto quickSearchMenu = getChildByIDRecursive("quick-search-menu");
		if (!quickSearchMenu) return true;

		auto randomButtonSprite = SearchButton::create("GJ_longBtn04_001.png", "Random", 0.5f, "GJ_sFollowedIcon_001.png", 0.5f);
		
		auto randomSprite = CCSprite::create("random.png"_spr);

		auto oldSprite = static_cast<CCSprite*>(randomButtonSprite->getChildren()->objectAtIndex(1));
		oldSprite->setVisible(false);

		randomSprite->setPosition(oldSprite->getPosition());

		randomButtonSprite->addChild(randomSprite);

		auto randomTabButton = CCMenuItemSpriteExtra::create(randomButtonSprite, this, menu_selector(MyLevelSearchLayer::onRandom));

		if (quickSearchMenu){
			quickSearchMenu->addChild(randomTabButton);
		}

		auto layout = RowLayout::create();
		layout->setGrowCrossAxis(true);
		layout->setCrossAxisOverflow(false);
		layout->setAxisAlignment(AxisAlignment::Center);
		layout->setCrossAxisAlignment(AxisAlignment::Center);
		layout->ignoreInvisibleChildren(true);

		quickSearchMenu->setContentSize({365, 116});
		quickSearchMenu->ignoreAnchorPointForPosition(false);
		quickSearchMenu->setPosition({quickSearchMenu->getPosition().x, winSize.height/2 + 28});
		quickSearchMenu->setLayout(layout);

	
		return true;
	}

	void onRandom(CCObject* obj){
		std::ostringstream query;
		bool addSeparator = false;

		for (int n = 0; n < 10000; n++){
			if (addSeparator) query << ",";
			query << utils::random::generate(128, 150000000);
			addSeparator = true;
		}

		m_searchInput->onClickTrackNode(false);
		auto transitionFade = CCTransitionFade::create(0.5, RandomLayer::scene());
		CCDirector::get()->pushScene(transitionFade);
	}

};
