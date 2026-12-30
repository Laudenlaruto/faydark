// VIGUIPage: its objects by name, and their values. The classes are partial.
#include "vicontainers.h"
#include "vicolor.h"
#include "vistring.h"

extern "C" int strcmp(const char *a, const char *b);

enum GUIType { GUITYPE_TEXT = 1, GUITYPE_TOGGLE = 2, GUITYPE_EDIT = 4, GUITYPE_COMBOBOX = 5 };

class VIGUIObject {
public:
    const char *GetName();
    GUIType GetGUIType();
    int GetDepthLevel();

    char pad0[148];
};

class VIGUIToggleDataModel {
public:
    void SetToggleState(bool on);
    bool GetToggleState();
};

class VIGUIToggleButton : public VIGUIObject {
public:
    VIGUIToggleDataModel *GetToggleDataModel();
};

class VIGUIStringDataModel {
public:
    void SetString(const char *text);
    const char *GetString();
};

class VIGUIText : public VIGUIObject {
public:
    VIGUIStringDataModel *GetStringDataModel();
    void SetTextColor(VIColor32F color);

    char pad94[252 - 148];
    int wide;                   // 0xFC
};

class VIGUIComboBox : public VIGUIText {
public:
    void Clear();
    void AddOption(char *text);
};

class VIGUIPage {
public:
    VIGUIObject *GetObjectByName(const char *name);
    const char *GetStringValue(const char *name);
    bool GetBoolValue(const char *name);
    void SetStringValue(const char *name, const char *value, bool wide);
    void SetStringValue(const char *name, const unsigned short *value, bool wide);
    void AddGUIObject(VIGUIObject *object);
    void SetBoolValue(const char *name, bool value);
    void ClearComboValues(const char *name);
    void AddComboValue(const char *name, const char *value);
    void SetLabelTextColor(const char *name, VIColor32F color);

    char pad0[64];
    VIList<VIGUIObject *> objects;  // 0x40
};

// Behind all that are not deeper.
void VIGUIPage::AddGUIObject(VIGUIObject *object)
{
    if (object) {
        objects.Size();
        int depth = object->GetDepthLevel();
        int i;
        for (i = objects.Begin(); i != objects.End(); i = objects.Next(i)) {
            VIGUIObject *other = ((VIList<VIGUIObject *>::Node *)i)->item;
            if (other && depth < other->GetDepthLevel())
                break;
        }
        objects.Insert(object, i);
    }
}

VIGUIObject *VIGUIPage::GetObjectByName(const char *name)
{
    for (int i = objects.Begin(); i != objects.End(); i = objects.Next(i)) {
        VIGUIObject *object = ((VIList<VIGUIObject *>::Node *)i)->item;
        if (object) {
            const char *objectName = object->GetName();
            if (objectName && strcmp(name, objectName) == 0)
                return object;
        }
    }
    return 0;
}

const char *VIGUIPage::GetStringValue(const char *name)
{
    VIGUIObject *object = GetObjectByName(name);
    if (object) {
        GUIType type = object->GetGUIType();
        if (type == GUITYPE_TEXT || type == GUITYPE_COMBOBOX) {
            VIGUIStringDataModel *model = ((VIGUIText *)object)->GetStringDataModel();
            if (model)
                return model->GetString();
        }
    }
    return 0;
}

bool VIGUIPage::GetBoolValue(const char *name)
{
    VIGUIObject *object = GetObjectByName(name);
    if (object && object->GetGUIType() == GUITYPE_TOGGLE) {
        VIGUIToggleDataModel *model = ((VIGUIToggleButton *)object)->GetToggleDataModel();
        if (model)
            return model->GetToggleState();
    }
    return false;
}

void VIGUIPage::SetStringValue(const char *name, const char *value, bool wide)
{
    VIGUIObject *object = GetObjectByName(name);
    if (object) {
        GUIType type = object->GetGUIType();
        if (type == GUITYPE_TEXT || type == GUITYPE_COMBOBOX) {
            VIGUIStringDataModel *model = ((VIGUIText *)object)->GetStringDataModel();
            if (model)
                model->SetString(value);
            ((VIGUIText *)object)->wide = wide;
        } else if (type == GUITYPE_EDIT) {
            VIGUIStringDataModel *model = ((VIGUIText *)object)->GetStringDataModel();
            if (model)
                model->SetString(value);
            ((VIGUIText *)object)->wide = wide;
        }
    }
}

void VIGUIPage::SetStringValue(const char *name, const unsigned short *value, bool wide)
{
    char narrow[1024];
    VIString::str16to8(narrow, sizeof(narrow), value);
    VIGUIObject *object = GetObjectByName(name);
    if (object) {
        GUIType type = object->GetGUIType();
        if (type == GUITYPE_TEXT || type == GUITYPE_COMBOBOX) {
            VIGUIStringDataModel *model = ((VIGUIText *)object)->GetStringDataModel();
            if (model)
                model->SetString(narrow);
            ((VIGUIText *)object)->wide = wide;
        } else if (type == GUITYPE_EDIT) {
            VIGUIStringDataModel *model = ((VIGUIText *)object)->GetStringDataModel();
            if (model)
                model->SetString(narrow);
            ((VIGUIText *)object)->wide = wide;
        }
    }
}

void VIGUIPage::SetBoolValue(const char *name, bool value)
{
    VIGUIObject *object = GetObjectByName(name);
    if (object && object->GetGUIType() == GUITYPE_TOGGLE) {
        VIGUIToggleDataModel *model = ((VIGUIToggleButton *)object)->GetToggleDataModel();
        if (model)
            model->SetToggleState(value);
    }
}

void VIGUIPage::ClearComboValues(const char *name)
{
    VIGUIObject *object = GetObjectByName(name);
    if (object && object->GetGUIType() == GUITYPE_COMBOBOX)
        ((VIGUIComboBox *)object)->Clear();
}

void VIGUIPage::AddComboValue(const char *name, const char *value)
{
    VIGUIObject *object = GetObjectByName(name);
    if (object && object->GetGUIType() == GUITYPE_COMBOBOX)
        ((VIGUIComboBox *)object)->AddOption((char *)value);
}

void VIGUIPage::SetLabelTextColor(const char *name, VIColor32F color)
{
    VIGUIObject *object = GetObjectByName(name);
    if (object) {
        GUIType type = object->GetGUIType();
        if (type == GUITYPE_TEXT || type == GUITYPE_COMBOBOX)
            ((VIGUIText *)object)->SetTextColor(color);
    }
}
