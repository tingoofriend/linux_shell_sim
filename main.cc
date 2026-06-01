#include "Entry.h"
#include "Directory.h"
#include "File.h"

#include <sstream>
#include <string>
#include <iomanip>

// This function finds directory with the given name(2nd argument) from the given path(1st argument)
// For example below finds "world" directory from the root directory
// find_directory(&root, "world");
Entry *find_directory(Directory *root, const std::string &path)
{
  // Implement your code here.
  // Leverage find member function.
  //...
  if (path.empty())
    return nullptr;

  std::stringstream ss(path);
  std::string token;

  Directory *current_dir = root;

  if (path == "root")
    return root;

  bool first_token = true;
  while (std::getline(ss, token, '/'))
  {
    if (token.empty())
      continue;

    if (first_token && token == "root")
    {
      first_token = false;
      current_dir = root;
      continue;
    }
    first_token = false;

    Entry *found = current_dir->find(token);

    if (found == nullptr)
    {
      return nullptr;
    }

    Directory *next_dir = dynamic_cast<Directory *>(found);

    if (next_dir)
    {
      current_dir = next_dir;
    }
    else
    {
      if (!ss.eof())
        return nullptr;
      return found;
    }
  }

  return current_dir;
}

void parse_parent_and_name(const std::string &full_path, std::string &parent_path, std::string &name)
{
  size_t last_slash = full_path.find_last_of('/');
  if (last_slash == std::string::npos)
  {
    parent_path = "";
    name = full_path;
  }
  else
  {
    parent_path = full_path.substr(0, last_slash);
    name = full_path.substr(last_slash + 1);
  }
}

void exec_cmd(Directory *root, std::string cmd)
{
  //*****Do NOT MODIFY START*****
  std::istringstream iss1(cmd), iss2(cmd);
  std::string token;
  std::getline(iss2, token, ' ');
  std::getline(iss1, token, ' ');
  //*****DO NOT MODIFY END*****

  // Implement your code here
  //...
  std::string command = token;

  if (command == "mkdir")
  {
    std::string path;
    iss1 >> path;

    std::string parent_path, dir_name;
    parse_parent_and_name(path, parent_path, dir_name);

    Entry *entry = find_directory(root, parent_path);
    Directory *parent = dynamic_cast<Directory *>(entry);

    if (!parent)
    {
      std::cout << "no such directory\n" << std::endl;
    }
    else
    {
      if (parent->find(dir_name))
      {
        std::cout << "directory already exists\n" << std::endl;
      }
      else
      {
        Directory *new_dir = new Directory(dir_name);
        if (!parent->add(new_dir))
        {
          delete new_dir;
        }
      }
    }
  }
  else if (command == "touch")
  {
    std::string path;
    iss1 >> path;

    std::string parent_path, file_name;
    parse_parent_and_name(path, parent_path, file_name);

    Entry *entry = find_directory(root, parent_path);
    Directory *parent = dynamic_cast<Directory *>(entry);

    if (!parent)
    {
      std::cout << "no such directory\n" << std::endl;
    }
    else
    {
      if (parent->find(file_name))
      {
        std::cout << "file already exists\n" << std::endl;
      }
      else
      {
        parent->add(new File(file_name));
      }
    }
  }
  else if (command == "ls")
  {
    std::string path;
    iss1 >> path;

    Entry *entry = find_directory(root, path);
    Directory *dir = dynamic_cast<Directory *>(entry);

    if (!dir)
    {
      std::cout << "no such directory\n" << std::endl;
    }
    else
    {
      std::cout << dir->content() << std::endl;
    }
  }
  else if (command == "tree")
  {
    std::string path;
    iss1 >> path;

    Entry *entry = find_directory(root, path);
    Directory *dir = dynamic_cast<Directory *>(entry);

    if (!dir)
    {
      std::cout << "no such directory\n" << std::endl;
    }
    else
    {
      dir->print(std::cout);
      std::cout << std::endl;
    }
  }
  else if (command == "cat")
  {
    std::string path;
    iss1 >> path;

    std::string parent_path, file_name;
    parse_parent_and_name(path, parent_path, file_name);

    Entry *entry = find_directory(root, parent_path);
    Directory *parent = dynamic_cast<Directory *>(entry);

    if (parent)
    {
      Entry *target = parent->find(file_name);
      File *file = dynamic_cast<File *>(target);
      if (file)
      {
        std::cout << file->content() << std::endl << std::endl;
      }
      else
      {
        std::cout << "no such file\n" << std::endl;
      }
    }
    else
    {
      std::cout << "no such file\n" << std::endl;
    }
  }
  else if (command == "echo")
  {
    std::string path;
    iss1 >> path;

    std::string content;
    std::getline(iss1, content);
    if (!content.empty() && content[0] == ' ')
    {
      content.erase(0, 1);
    }

    std::string parent_path, file_name;
    parse_parent_and_name(path, parent_path, file_name);

    Entry *entry = find_directory(root, parent_path);
    Directory *parent = dynamic_cast<Directory *>(entry);

    if (parent)
    {
      Entry *target = parent->find(file_name);
      File *file = dynamic_cast<File *>(target);

      if (target && !file)
      {
      }
      else if (file)
      {
        std::cout << file->content(content) << std::endl;
      }
      else
      {
        parent->add(new File(file_name, content));
      }
    }
  }
  else if (command == "mv")
  {
    std::string src_path, dst_path;
    iss1 >> src_path >> dst_path;

    std::string src_parent_path, src_name;
    parse_parent_and_name(src_path, src_parent_path, src_name);

    Entry *src_parent_entry = find_directory(root, src_parent_path);
    Directory *src_parent = dynamic_cast<Directory *>(src_parent_entry);

    Entry *dst_entry = find_directory(root, dst_path);
    Directory *dst_dir = dynamic_cast<Directory *>(dst_entry);

    if (!src_parent || !src_parent->find(src_name))
    {
      std::cout << "no such file or directory\n" << std::endl;
    }
    else if (!dst_dir)
    {
      std::cout << "no such file or directory\n" << std::endl;
    }
    else
    {
      Entry *target = src_parent->remove(src_name);
      if (!dst_dir->add(target))
      {
        src_parent->add(target);
      }
    }
  }
  else if (command == "cp")
  {
    std::string src_path, dst_path;
    iss1 >> src_path >> dst_path;

    std::string src_parent_path, src_name;
    parse_parent_and_name(src_path, src_parent_path, src_name);

    Entry *src_parent_entry = find_directory(root, src_parent_path);
    Directory *src_parent = dynamic_cast<Directory *>(src_parent_entry);

    Entry *dst_entry = find_directory(root, dst_path);
    Directory *dst_dir = dynamic_cast<Directory *>(dst_entry);

    if (!src_parent || !src_parent->find(src_name))
    {
      std::cout << "no such file or directory\n" << std::endl;
    }
    else if (!dst_dir)
    {
      std::cout << "no such file or directory\n" << std::endl;
    }
    else
    {
      if (dst_dir->find(src_name))
      {
        std::cout << "file already exists\n" << std::endl;
      }
      else
      {
        Entry *original = src_parent->find(src_name);
        Entry *copy = original->clone();
        if (!dst_dir->add(copy))
        {
          delete copy;
        }
      }
    }
  }
  else if (command == "rmdir")
  {
    std::string path;
    iss1 >> path;

    std::string parent_path, dir_name;
    parse_parent_and_name(path, parent_path, dir_name);

    Entry *parent_entry = find_directory(root, parent_path);
    Directory *parent = dynamic_cast<Directory *>(parent_entry);

    if (parent)
    {
      Entry *target = parent->find(dir_name);
      Directory *target_dir = dynamic_cast<Directory *>(target);

      if (target_dir)
      {
        Entry *removed = parent->remove(dir_name);
        delete removed;
      }
      else
      {
        std::cout << "no such directory\n" << std::endl;
      }
    }
    else
    {
      std::cout << "no such directory\n" << std::endl;
    }
  }
  else if (command == "rm")
  {
    std::string path;
    iss1 >> path;

    std::string parent_path, file_name;
    parse_parent_and_name(path, parent_path, file_name);

    Entry *parent_entry = find_directory(root, parent_path);
    Directory *parent = dynamic_cast<Directory *>(parent_entry);

    if (parent)
    {
      Entry *target = parent->find(file_name);
      File *target_file = dynamic_cast<File *>(target);

      if (target_file)
      {
        Entry *removed = parent->remove(file_name);
        delete removed;
      }
      else
      {
        std::cout << "no such file\n" << std::endl;
      }
    }
    else
    {
      std::cout << "no such file\n" << std::endl;
    }
  }
}

int main()
{
  //*****Do NOT MODIFY START*****
  Directory root("root");
  root.add(new Directory("hello"));
  std::cout << root << std::endl; // this prints all the directories and files in root directory. (the result of tree command)

  std::string inputBuffer;
  while (1)
  {
    std::getline(std::cin, inputBuffer);
    if (inputBuffer.compare("exit") == 0)
      break;
    exec_cmd(&root, inputBuffer);
  }
  //*****DO NOT MODIFY END*****
}
