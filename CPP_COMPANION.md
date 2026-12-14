# C++ companion

The C++11 library builds a bounded migration plan from validated operation fields. It quotes conservative SQL identifiers, restricts types, reverses rollback order, and marks dropped-column rollback as manual. The Python CLI remains the JSON parser and user-facing planner; this library does not connect to or execute against a database.

Host validation: `cmake -S . -B build && cmake --build build && ctest --test-dir build`.

SQL syntax and transactional behavior vary by database. Review generated SQL and take backups before applying migrations. No database engine or production schema was tested.
