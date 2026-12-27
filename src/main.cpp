#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <cmath>

using namespace geode::prelude;

class $modify(CubeTrailPlayer, PlayerObject) {
    struct Fields {
        float m_hue = 0.0f;
    };

    static ccColor3B hsvToRgb(float h, float s, float v) {
        float c = v * s;
        float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
        float m = v - c;
        float r = 0, g = 0, b = 0;

        if (h < 60) { r = c; g = x; b = 0; }
        else if (h < 120) { r = x; g = c; b = 0; }
        else if (h < 180) { r = 0; g = c; b = x; }
        else if (h < 240) { r = 0; g = x; b = c; }
        else if (h < 300) { r = x; g = 0; b = c; }
        else { r = c; g = 0; b = x; }

        return ccc3(
            static_cast<GLubyte>((r + m) * 255),
            static_cast<GLubyte>((g + m) * 255),
            static_cast<GLubyte>((b + m) * 255)
        );
    }

    bool isCubeMode() {
        return !m_isShip && !m_isBall && !m_isBird &&
               !m_isDart && !m_isRobot && !m_isSpider && !m_isSwing;
    }

    void update(float dt) {
        PlayerObject::update(dt);

        if (!m_regularTrail) return;

        if (isCubeMode()) {
            // Запускаем генерацию точек шлейфа (без этого линия не рисуется)
            this->activateStreak();
            m_regularTrail->setVisible(true);
            m_regularTrail->setStroke(14.0f);

            m_fields->m_hue = std::fmod(m_fields->m_hue + dt * 180.0f, 360.0f);
            ccColor3B rainbowColor = hsvToRgb(m_fields->m_hue, 0.85f, 1.0f);

            m_regularTrail->setColor(rainbowColor);
            m_regularTrail->setOpacity(255);
        }
    }

    // Не даём игре отключать шлейф при прыжках и падениях в режиме куба
    void deactivateStreak(bool stop) {
        if (isCubeMode()) return;
        PlayerObject::deactivateStreak(stop);
    }
};
