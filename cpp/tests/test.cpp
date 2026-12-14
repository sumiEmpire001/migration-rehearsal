#include "migration_plan.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 auto p=migration::build({"add_column","rename_column","drop_column"},{"users","users","users"},{"age","name","legacy"},{"INTEGER","",""},{"","display_name",""});
 assert(p.forward.size()==3 && p.rollback.size()==3 && p.warnings.size()==1);
 assert(p.forward[0]=="ALTER TABLE \"users\" ADD COLUMN \"age\" INTEGER;");
 assert(p.rollback[0].find("MANUAL RESTORE")!=std::string::npos);
 bool bad=false; try { migration::quote_identifier("x; DROP TABLE users"); } catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try { migration::build({"add_column"},{"t"},{"x"},{"BLOB"},{""}); } catch(const std::invalid_argument&){bad=true;} assert(bad);
}
