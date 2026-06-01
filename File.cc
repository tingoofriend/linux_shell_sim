#include "File.h"
#include <iomanip>

//DO NOT MODIFY START
File::~File() = default;

Entry* File::clone() const
{
    return new File(*this);
}
//DO NOT MODIFY END

//Implement constructor, member functions in File class
//write your code here
//...
File::File(const std::string& name, const std::string& content)
    : name_(name), text_(content)
{
}

File::File(const File& o)
    : Entry(o), name_(o.name_), text_(o.text_)
{
}

const std::string& File::name() const
{
    return name_;
}

void File::print(std::ostream& os, size_t indent) const
{
    size_t actual_indent = 0;

    if (indent > 0) {
        actual_indent = indent * 3 - 1;
    } else {
        actual_indent = 2; 
    }

    os << std::setw(actual_indent) << std::setfill(' ') << "" << "* " << name_ << std::endl;
}

std::string File::content() const
{
    return text_;
}

std::string File::content(const std::string& text)
{
    text_ = text;
    return "Content updated!\n";
}