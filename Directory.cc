#include "Directory.h"

#include <iomanip>
#include <sstream>

// DO NOT MODIFY THIS START
Entry *Directory::clone() const
{
    return new Directory(*this);
}
// DO NOT MODIFY THIS END

// Implement constructor, destructor, member functions of the Directory class.
//...

Directory::Directory(const std::string &name)
    : name_(name), count_(0)
{
    for (size_t i = 0; i < maxcount_; ++i)
    {
        entries_[i] = nullptr;
    }
}

Directory::Directory(const Directory &o)
    : Entry(o), name_(o.name_), count_(o.count_)
{
    for (size_t i = 0; i < maxcount_; ++i)
    {
        if (o.entries_[i])
        {
            entries_[i] = o.entries_[i]->clone(); // Deep copy
        }
        else
        {
            entries_[i] = nullptr;
        }
    }
}

Directory::~Directory()
{
    for (size_t i = 0; i < maxcount_; ++i)
    {
        delete entries_[i];
        entries_[i] = nullptr;
    }
}

const std::string &Directory::name() const
{
    return name_;
}

void Directory::print(std::ostream &os, size_t indent) const
{
    if (indent == 0)
    {
        os << "* " << name_ << std::endl;
    }
    else
    {
        size_t actual_indent = indent * 3;
        os << std::setw(actual_indent) << std::setfill(' ') << "" << "* " << name_ << std::endl;
    }

    for (size_t i = 0; i < count_; ++i)
    {
        if (entries_[i])
        {
            entries_[i]->print(os, indent + 1);
        }
    }
}

std::string Directory::content() const
{
    std::stringstream ss;
    if(count_ == 0)
    {
        ss << '\n';
        return ss.str();
    }
    for (size_t i = 0; i < count_; ++i)
    {
        if (entries_[i])
        {
            ss << entries_[i]->name() << '\n';
        }
    }
    return ss.str();
}

size_t Directory::count() const
{
    return count_;
}

Entry *Directory::find(const std::string &name)
{
    for (size_t i = 0; i < count_; ++i)
    {
        if (entries_[i] && entries_[i]->name() == name)
        {
            return entries_[i];
        }
    }
    return nullptr;
}

bool Directory::add(Entry *entry)
{
    if (count_ < maxcount_)
    {
        entries_[count_] = entry;
        count_++;
        return true;
    }
    return false;
}

Entry *Directory::remove(const std::string &name)
{
    for (size_t i = 0; i < count_; ++i)
    {
        if (entries_[i] && entries_[i]->name() == name)
        {
            Entry *removed_entry = entries_[i];

            for (size_t j = i; j < count_ - 1; ++j)
            {
                entries_[j] = entries_[j + 1];
            }

            entries_[count_ - 1] = nullptr;
            count_--;
            return removed_entry;
        }
    }
    return nullptr;
}