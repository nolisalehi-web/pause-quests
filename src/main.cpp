#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(PauseQuestsLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto play = PlayLayer::get();
        if (!play || !play->m_level) return;

        auto win = CCDirector::get()->getWinSize();
        auto panel = CCNode::create();
        panel->setPosition({win.width - 78.f, win.height / 2.f});
        panel->setID("panel"_spr);
        this->addChild(panel, 20);

        auto label = [panel](std::string const& text, char const* font, float y, float scale) {
            auto l = CCLabelBMFont::create(text.c_str(), font);
            l->setPosition({0.f, y});
            l->limitLabelWidth(130.f, scale, 0.1f);
            panel->addChild(l, 2);
        };

        label(fmt::format("Attempts: {}", play->m_level->m_attempts.value()), "goldFont.fnt", 100.f, 0.6f);
        label("Quests:", "goldFont.fnt", 75.f, 0.7f);

        auto stats = GameStatsManager::sharedState();
        for (int slot = 1; slot <= 3; slot++) {
            float y = 40.f - (slot - 1) * 55.f;

            auto box = CCLayerColor::create({0, 0, 0, 150}, 140.f, 50.f);
            box->setPosition({-70.f, y - 25.f});
            panel->addChild(box, 0);

            auto quest = stats->getChallenge(slot);
            if (!quest) {
                label("No quest yet", "bigFont.fnt", y, 0.35f);
                continue;
            }

            int goal = quest->m_goal.value();
            int count = std::min(quest->m_count.value(), goal);

            char const* thing = "items";
            switch (static_cast<int>(quest->m_challengeType)) {
                case 1: thing = "orbs"; break;
                case 2: thing = "user coins"; break;
                case 3: thing = "stars"; break;
                case 4: thing = "moons"; break;
            }

            std::string name = quest->m_name;
            label(name, "goldFont.fnt", y + 15.f, 0.5f);
            label(fmt::format("Collect {} {}", goal, thing), "bigFont.fnt", y + 3.f, 0.3f);
            label(fmt::format("{}/{}   +{} diamonds", count, goal, quest->m_reward.value()), "bigFont.fnt", y - 8.f, 0.3f);

            float ratio = goal > 0 ? static_cast<float>(count) / goal : 0.f;
            auto fill = CCLayerColor::create({80, 255, 60, 255}, 120.f * ratio, 5.f);
            fill->setPosition({-60.f, y - 20.f});
            panel->addChild(fill, 1);
        }
    }
};
