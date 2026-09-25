#include <Config.h>

String Config::makeStorageKey(const Entry& entry)
{
    String fullKey = entry.nameSpace + "." + entry.key;
    return String("k") + String(hashKey(fullKey), HEX);
}

uint32_t Config::hashKey(const String& value)
{
    // FNV-1a 32-bit
    uint32_t hash = 2166136261UL;
    for (size_t i = 0; i < value.length(); ++i) {
        hash ^= static_cast<uint8_t>(value[i]);
        hash *= 16777619UL;
    }
    return hash;
}

bool Config::has(
    const String& nameSpace,
    const String& key
) const
{
    String fullKey = makeKey(nameSpace, key);
    return _values.find(fullKey.c_str()) != _values.end();
}

bool Config::remove(
    const String& nameSpace,
    const String& key
)
{
    String fullKey = makeKey(nameSpace, key);
    auto it = _values.find(fullKey.c_str());
    if (it == _values.end()) {
        return false;
    }
    _values.erase(it);
    return true;
}

bool Config::reset(
    const String& nameSpace,
    const String& key
)
{
    String fullKey = makeKey(nameSpace, key);
    auto it = _values.find(fullKey.c_str());
    if (it == _values.end()) {
        return false;
    }
    it->second.value = it->second.defaultValue;
    return true;
}

void Config::clear()
{
    _values.clear();
}

size_t Config::count() const
{
    return _values.size();
}

bool Config::assignValue(
    const Value& value,
    bool& output
)
{
    if (value.type() != Value::Type::BOOL)
        return false;
    output = value.asBool();
    return true;
}

bool Config::assignValue(
    const Value& value,
    int& output
)
{
    if (value.type() != Value::Type::INT)
        return false;
    output = value.asInt();
    return true;
}

bool Config::assignValue(
    const Value& value,
    uint32_t& output
)
{
    if (value.type() != Value::Type::UINT32)
        return false;
    output = value.asUInt32();
    return true;
}

bool Config::assignValue(
    const Value& value,
    float& output
)
{
    if (value.type() != Value::Type::FLOAT)
        return false;
    output = value.asFloat();
    return true;
}

bool Config::assignValue(
    const Value& value,
    double& output
)
{
    if (value.type() != Value::Type::DOUBLE)
        return false;

    output = value.asDouble();
    return true;
}

bool Config::assignValue(
    const Value& value,
    String& output
)
{
    if (value.type() != Value::Type::STRING)
        return false;
    output = value.asString();
    return true;
}

void Config::printValue(const Value& value)
{
    switch (value.type()) {
        case Value::Type::BOOL:
            Serial.print(value.asBool() ? "true" : "false");
            break;
        case Value::Type::INT:
            Serial.print(value.asInt());
            break;
        case Value::Type::UINT32:
            Serial.print(value.asUInt32());
            break;
        case Value::Type::FLOAT:
            Serial.print(value.asFloat());
            break;
        case Value::Type::DOUBLE:
            Serial.print(value.asDouble());
            break;
        case Value::Type::STRING:
            Serial.print(value.asString());
            break;
        default:
            Serial.print("none");
            break;
    }
}

void Config::print() const
{
    Serial.println();
    Serial.println("=== Configuration ===");
    for (const auto& item : _values) {
        const Entry& entry = item.second;
        Serial.print(entry.nameSpace);
        Serial.print(".");
        Serial.print(entry.key);
        Serial.print(" = ");
        printValue(entry.value);
        Serial.print(" (default: ");
        printValue(entry.defaultValue);
        Serial.println(")");
    }
    Serial.println("=====================");
}

bool Config::save(const char* storageNamespace) const
{
    Preferences preferences;
    if (!preferences.begin(storageNamespace, false)) {
        return false;
    }
    for (const auto& item : _values) {
        const Entry& entry = item.second;
        String storageKey = makeStorageKey(entry);
        switch (entry.value.type()) {
            case Value::Type::BOOL:
                preferences.putBool(
                    storageKey.c_str(),
                    entry.value.asBool()
                );
                break;
            case Value::Type::INT:
                preferences.putInt(
                    storageKey.c_str(),
                    entry.value.asInt()
                );
                break;
            case Value::Type::UINT32:
                preferences.putUInt(
                    storageKey.c_str(),
                    entry.value.asUInt32()
                );
                break;
            case Value::Type::FLOAT:
                preferences.putFloat(
                    storageKey.c_str(),
                    entry.value.asFloat()
                );
                break;
            case Value::Type::DOUBLE:
                preferences.putDouble(
                    storageKey.c_str(),
                    entry.value.asDouble()
                );
                break;
            case Value::Type::STRING:
                preferences.putString(
                    storageKey.c_str(),
                    entry.value.asString()
                );
                break;
            default:
                break;
        }
    }
    preferences.end();
    return true;
}

bool Config::load(const char* storageNamespace)
{
    Preferences preferences;
    if (!preferences.begin(storageNamespace, true)) {
        return false;
    }
    for (auto& item : _values) {
        Entry& entry = item.second;
        String storageKey = makeStorageKey(entry);
        if (!preferences.isKey(storageKey.c_str())) {
            continue;
        }
        switch (entry.value.type()) {
            case Value::Type::BOOL:
                entry.value = Value(
                    preferences.getBool(
                        storageKey.c_str(),
                        entry.defaultValue.asBool()
                    )
                );
                break;
            case Value::Type::INT:
                entry.value = Value(
                    preferences.getInt(
                        storageKey.c_str(),
                        entry.defaultValue.asInt()
                    )
                );
                break;
            case Value::Type::UINT32:
                entry.value = Value(
                    preferences.getUInt(
                        storageKey.c_str(),
                        entry.defaultValue.asUInt32()
                    )
                );
                break;
            case Value::Type::FLOAT:
                entry.value = Value(
                    preferences.getFloat(
                        storageKey.c_str(),
                        entry.defaultValue.asFloat()
                    )
                );
                break;
            case Value::Type::DOUBLE:
                entry.value = Value(
                    preferences.getDouble(
                        storageKey.c_str(),
                        entry.defaultValue.asDouble()
                    )
                );
                break;
            case Value::Type::STRING:
                entry.value = Value(
                    preferences.getString(
                        storageKey.c_str(),
                        entry.defaultValue.asString()
                    )
                );
                break;
            default:
                break;
        }
    }
    preferences.end();
    return true;
}

