#pragma once
#include <Geode/utils/cocos.hpp>
#include <VirtualDOMAPI.hpp>
#include <Geode/loader/EventExport.hpp>
#include <matjson.hpp>

#undef MY_MOD_ID
#define MY_MOD_ID "camila314.uidesigner"
using namespace geode::prelude;

namespace uidesigner {
    class VirtualNode : public CCNode {
        friend class VirtualDOMManager;
        struct Impl final {
            int m_nodeSelection = 0;
            std::string m_store;
        };
        std::unique_ptr<Impl> m_extraData;
    protected:
        Ref<CCNode> m_tether;
    public:
        VirtualNode() { init(); }

        // virtuals stay inline so other mods get a vtable, they just forward to the exported *Impl fns
        bool init() override { return initImpl(); }
        void addChild(CCNode* a, int b, int c) override { addChildImpl(a, b, c); }
        void removeFromParent() override { removeFromParentImpl(); }
        void update(float dt) override { updateImpl(dt); }

        virtual void settings() { settingsImpl(); }
        virtual void updateTether() { updateTetherImpl(); }
        virtual std::string emitCode(int indent = 0) { return emitCodeImpl(indent); }
        virtual void addTetherChild(VirtualNode* a) { addTetherChildImpl(a); }
        virtual matjson::Value exportJSON() { return exportJSONImpl(); }
        virtual void importJSON(matjson::Value value) { importJSONImpl(std::move(value)); }

        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, bool, initImpl, (), (this));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, addChildImpl, (CCNode* a, int b, int c), (this, a, b, c));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, removeFromParentImpl, (), (this));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, updateImpl, (float dt), (this, dt));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, settingsImpl, (), (this));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, updateTetherImpl, (), (this));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, std::string, emitCodeImpl, (int indent), (this, indent));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, addTetherChildImpl, (VirtualNode* a), (this, a));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, matjson::Value, exportJSONImpl, (), (this));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, importJSONImpl, (matjson::Value value), (this, value));

        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, void, replaceTether, (CCNode* tether), (this, tether));
        GEODE_EVENT_EXPORT_MEMBER(VirtualNode, std::string, emitAttributes, (matjson::Value json, int indent = 0), (this, json, indent));
    };
}
