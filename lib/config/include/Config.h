#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include <map>
#include <string>

class Config {
public:
    class Value {
    public:
        enum class Type {
            NONE,
            BOOL,
            INT,
            UINT32,
            FLOAT,
            DOUBLE,
            STRING
        };

        Value() : _type(Type::NONE) {}
        Value(bool value) : _type(Type::BOOL), _boolValue(value) {}
        Value(int value) : _type(Type::INT), _intValue(value) {}
        Value(uint32_t value) : _type(Type::UINT32), _uint32Value(value) {}
        Value(float value) : _type(Type::FLOAT), _floatValue(value) {}
        Value(double value) : _type(Type::DOUBLE), _doubleValue(value) {}
        Value(const String& value)
            : _type(Type::STRING), _stringValue(value) {}

        Type type() const {
            return _type;
        }
        bool asBool() const { return _boolValue; }
        int asInt() const { return _intValue; }
        uint32_t asUInt32() const { return _uint32Value; }
        float asFloat() const { return _floatValue; }
        double asDouble() const { return _doubleValue; }
        const String& asString() const { return _stringValue; }

    private:
        Type _type = Type::NONE;
        bool _boolValue = false;
        int _intValue = 0;
        uint32_t _uint32Value = 0;
        float _floatValue = 0.0f;
        double _doubleValue = 0.0;
        String _stringValue;
    };

    template <typename T>
    void add(
        const String& nameSpace,
        const String& key,
        const T& defaultValue
    ) {
        String fullKey = makeKey(nameSpace, key);
        if (_values.find(fullKey.c_str()) != _values.end()) {
            return;
        }

        Entry entry;
        entry.nameSpace = nameSpace;
        entry.key = key;
        entry.defaultValue = Value(defaultValue);
        entry.value = entry.defaultValue;
        _values[fullKey.c_str()] = entry;
    }

    template <typename T>
    bool set(
        const String& nameSpace,
        const String& key,
        const T& value
    ) {
        String fullKey = makeKey(nameSpace, key);
        auto it = _values.find(fullKey.c_str());
        if (it == _values.end()) {
            return false;
        }
        Value newValue(value);
        if (newValue.type() != it->second.value.type()) {
            return false;
        }
        it->second.value = newValue;
        return true;
    }

    // Get configuration
    template <typename T>
    bool get(
        const String& nameSpace,
        const String& key,
        T& output
    ) const {
        String fullKey = makeKey(nameSpace, key);
        auto it = _values.find(fullKey.c_str());
        if (it == _values.end()) {
            return false;
        }
        return assignValue(it->second.value, output);
    }

    // Get with fallback
    template <typename T>
    T get(
        const String& nameSpace,
        const String& key,
        const T& fallback
    ) const {
        T value;
        if (get(nameSpace, key, value)) {
            return value;
        }
        return fallback;
    }

    // Check existence
    bool has(
        const String& nameSpace,
        const String& key
    ) const;

    // Remove configuration
    bool remove(
        const String& nameSpace,
        const String& key
    );
    // Reset to default
    bool reset(
        const String& nameSpace,
        const String& key
    );
    // Remove everything
    void clear();
    // Number of configurations
    size_t count() const;
    // Print all configurations
    void print() const;
    // NVS
    bool save(const char* storageNamespace = "config") const;
    bool load(const char* storageNamespace = "config");
private:
    struct Entry {
        String nameSpace;
        String key;
        Value defaultValue;
        Value value;
    };
    std::map<std::string, Entry> _values;
    static String makeKey(
        const String& nameSpace,
        const String& key
    ) {
        return nameSpace + "." + key;
    }
    // Generate short NVS key
    static String makeStorageKey(const Entry& entry);
    static uint32_t hashKey(const String& value);
    static bool assignValue(
        const Value& value,
        bool& output
    );
    static bool assignValue(
        const Value& value,
        int& output
    );
    static bool assignValue(
        const Value& value,
        uint32_t& output
    );
    static bool assignValue(
        const Value& value,
        float& output
    );
    static bool assignValue(
        const Value& value,
        double& output
    );
    static bool assignValue(
        const Value& value,
        String& output
    );
    static void printValue(const Value& value);
};