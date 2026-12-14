#pragma once
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>
namespace migration {
inline std::string quote_identifier(const std::string& s) {
 if(s.empty() || !(std::isalpha(static_cast<unsigned char>(s[0])) || s[0]=='_')) throw std::invalid_argument("invalid identifier");
 for(unsigned char c:s) if(!(std::isalnum(c)||c=='_')) throw std::invalid_argument("invalid identifier");
 return "\"" + s + "\"";
}
struct Plan { std::vector<std::string> forward, rollback, warnings; };
inline Plan build(const std::vector<std::string>& actions,const std::vector<std::string>& tables,const std::vector<std::string>& columns,const std::vector<std::string>& types,const std::vector<std::string>& targets) {
 if(actions.size()!=tables.size()||actions.size()!=columns.size()||actions.size()!=types.size()||actions.size()!=targets.size()) throw std::invalid_argument("operation fields mismatch");
 if(actions.size()>256) throw std::invalid_argument("too many operations");
 Plan p; std::vector<std::string> reverse;
 for(std::size_t i=0;i<actions.size();++i) {
  const std::string t=quote_identifier(tables[i]);
  if(actions[i]=="add_column") {
   const std::string c=quote_identifier(columns[i]);
   const std::string& ty=types[i];
   if(ty!="TEXT"&&ty!="INTEGER"&&ty!="BOOLEAN"&&ty!="REAL"&&ty!="DATE") throw std::invalid_argument("unsupported type");
   p.forward.push_back("ALTER TABLE "+t+" ADD COLUMN "+c+" "+ty+";");
   reverse.push_back("ALTER TABLE "+t+" DROP COLUMN "+c+";");
  } else if(actions[i]=="rename_column") {
   const std::string a=quote_identifier(columns[i]), b=quote_identifier(targets[i]);
   if(a==b) throw std::invalid_argument("rename source equals target");
   p.forward.push_back("ALTER TABLE "+t+" RENAME COLUMN "+a+" TO "+b+";");
   reverse.push_back("ALTER TABLE "+t+" RENAME COLUMN "+b+" TO "+a+";");
  } else if(actions[i]=="drop_column") {
   const std::string c=quote_identifier(columns[i]);
   p.forward.push_back("ALTER TABLE "+t+" DROP COLUMN "+c+";");
   reverse.push_back("-- MANUAL RESTORE REQUIRED: "+t+"."+c);
   p.warnings.push_back("step "+std::to_string(i+1)+": dropping a column destroys data");
  } else throw std::invalid_argument("unsupported action");
 }
 p.rollback.assign(reverse.rbegin(),reverse.rend()); return p;
}
}
