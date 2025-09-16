#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
using namespace geode::prelude;

class $modify(RGBPlayer, PlayerObject) {
    struct Fields {
        float hue = 0.f;
    };

    ccColor3B hsvToRgb(float h, float s, float v) {
        float c = v * s;
        float x = c * (1 - fabs(fmod(h / 60.0f, 2) - 1));
        float m = v - c;

        float r, g, b;
        if (h < 60)       { r = c; g = x; b = 0; }
        else if (h < 120) { r = x; g = c; b = 0; }
        else if (h < 180) { r = 0; g = c; b = x; }
        else if (h < 240) { r = 0; g = x; b = c; }
        else if (h < 300) { r = x; g = 0; b = c; }
        else              { r = c; g = 0; b = x; }

        return {
            static_cast<GLubyte>((r + m) * 255),
            static_cast<GLubyte>((g + m) * 255),
            static_cast<GLubyte>((b + m) * 255)
        };
    }

    void update(float dt) {
        PlayerObject::update(dt);

        // get configurations
        auto mod = Mod::get();
        float settingSpeed = mod->getSettingValue<int>("speed");
        std::string colorMode = mod->getSettingValue<std::string>("color-mode");
        
        bool cubeRgb = mod->getSettingValue<bool>("cube-rgb");
        bool shipRgb = mod->getSettingValue<bool>("ship-rgb");
        bool ballRgb = mod->getSettingValue<bool>("ball-rgb");
        bool ufoRgb = mod->getSettingValue<bool>("ufo-rgb");
        bool waveRgb = mod->getSettingValue<bool>("wave-rgb");
        bool robotRgb = mod->getSettingValue<bool>("robot-rgb");
        bool spiderRgb = mod->getSettingValue<bool>("spider-rgb");
        bool swingRgb = mod->getSettingValue<bool>("swing-rgb");
        bool jetpackRgb = mod->getSettingValue<bool>("jetpack-rgb");

        float speed = settingSpeed * 5.0f;

        // update hue
        m_fields->hue += dt * speed;
        if (m_fields->hue >= 360.f) m_fields->hue -= 360.f;

        ccColor3B rgbColor = hsvToRgb(m_fields->hue, 1.0f, 1.0f);

        // apply to game mode and settings
        
        // Cubo (modo normal)
        if (cubeRgb && m_iconSprite && !m_isShip && !m_isBird && !m_isBall && !m_isDart && !m_isRobot && !m_isSpider && !m_isSwing) {
            if (colorMode == "primary" || colorMode == "both") {
                m_iconSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_iconSpriteSecondary) {
                m_iconSpriteSecondary->setColor(rgbColor);
            }
        }
        
        // Ship
        if (shipRgb && m_isShip) {
            // apply to ship
            if (m_vehicleSprite && (colorMode == "primary" || colorMode == "both")) {
                m_vehicleSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_vehicleSpriteSecondary) {
                m_vehicleSpriteSecondary->setColor(rgbColor);
            }
            // apply to cube
            if (m_iconSprite && (colorMode == "primary" || colorMode == "both")) {
                m_iconSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_iconSpriteSecondary) {
                m_iconSpriteSecondary->setColor(rgbColor);
            }
        }
        
        // Ball
        if (ballRgb && m_isBall && m_iconSprite) {
            if (colorMode == "primary" || colorMode == "both") {
                m_iconSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_iconSpriteSecondary) {
                m_iconSpriteSecondary->setColor(rgbColor);
            }
        }
        
        // UFO
        if (ufoRgb && m_isBird) {
            // apply to ufo
            if (m_vehicleSprite && (colorMode == "primary" || colorMode == "both")) {
                m_vehicleSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_vehicleSpriteSecondary) {
                m_vehicleSpriteSecondary->setColor(rgbColor);
            }
            // apply to glass
            if ((colorMode == "primary" || colorMode == "both") && m_birdVehicle) {
                m_birdVehicle->setColor(rgbColor);
            }
            // apply to cube
            if (m_iconSprite && (colorMode == "primary" || colorMode == "both")) {
                m_iconSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_iconSpriteSecondary) {
                m_iconSpriteSecondary->setColor(rgbColor);
            }
        }
        
        // Wave
        if (waveRgb && m_isDart && m_iconSprite) {
            if (colorMode == "primary" || colorMode == "both") {
                m_iconSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_iconSpriteSecondary) {
                m_iconSpriteSecondary->setColor(rgbColor);
            }
        }
        
        // Robot - fixed for secondary color :,)
        if (robotRgb && m_isRobot) {
            // using the PlayerObject method
            if (colorMode == "secondary" || colorMode == "both") {
                this->setSecondColor(rgbColor);
            }
            
            if (m_robotSprite) {
                if (colorMode == "primary" || colorMode == "both") {
                    m_robotSprite->setColor(rgbColor);
                }
            }
            // apply to sprites in the batch node¿?
            if (m_robotBatchNode && (colorMode == "primary" || colorMode == "both")) {
                auto children = m_robotBatchNode->getChildren();
                if (children) {
                    CCObject* child;
                    CCARRAY_FOREACH(children, child) {
                        auto sprite = dynamic_cast<CCSprite*>(child);
                        if (sprite) {
                            sprite->setColor(rgbColor);
                        }
                    }
                }
            }
        }
        
        // Spider - fixed for secondary color :,)
        if (spiderRgb && m_isSpider) {
            // using the PlayerObject method
            if (colorMode == "secondary" || colorMode == "both") {
                this->setSecondColor(rgbColor);
            }
            
            if (m_spiderSprite) {
                if (colorMode == "primary" || colorMode == "both") {
                    m_spiderSprite->setColor(rgbColor);
                }
            }
            // apply to sprites in the batch node¿?
            if (m_spiderBatchNode && (colorMode == "primary" || colorMode == "both")) {
                auto children = m_spiderBatchNode->getChildren();
                if (children) {
                    CCObject* child;
                    CCARRAY_FOREACH(children, child) {
                        auto sprite = dynamic_cast<CCSprite*>(child);
                        if (sprite) {
                            sprite->setColor(rgbColor);
                        }
                    }
                }
            }
        }
        
        // Swing
        if (swingRgb && m_isSwing && m_iconSprite) {
            if (colorMode == "primary" || colorMode == "both") {
                m_iconSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_iconSpriteSecondary) {
                m_iconSpriteSecondary->setColor(rgbColor);
            }
        }
        
        // Jetpack 
        if (jetpackRgb && m_vehicleSprite) {
            // apply to jetpack
            if (colorMode == "primary" || colorMode == "both") {
                m_vehicleSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_vehicleSpriteSecondary) {
                m_vehicleSpriteSecondary->setColor(rgbColor);
            }
            // apply to cube
            if (m_iconSprite && (colorMode == "primary" || colorMode == "both")) {
                m_iconSprite->setColor(rgbColor);
            }
            if ((colorMode == "secondary" || colorMode == "both") && m_iconSpriteSecondary) {
                m_iconSpriteSecondary->setColor(rgbColor);
            }
        }
    }
};