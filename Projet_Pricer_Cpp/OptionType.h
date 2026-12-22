#ifndef OPTIONTYPE_H
#define OPTIONTYPE_H

// Enumeration commune pour distinguer call et put sans chaines de caracteres.
enum class OptionType {
    call,
    put
};

// Le sujet utilise optionType avec un o minuscule.
using optionType = OptionType;

#endif
