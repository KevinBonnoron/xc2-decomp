#pragma once

// Inferred role: function of a plugin table, which ends with an entry without name; original name unknown.
struct unknown009 {
  const char *unknown00; // Inferred role: name of the function; original member name unknown.
  void *unknown08;       // Inferred role: function; original member name unknown.
};

// Inferred role: property of an object class, the table ends with an entry without name; original name unknown.
struct unknown011 {
  const char *unknown00; // Inferred role: name of the property; original member name unknown.
  void *unknown08;       // Inferred role: unused here; original member name unknown.
  void *unknown10;       // Inferred role: unused here; original member name unknown.
  int unknown18;         // Inferred role: length of the name; original member name unknown.
  int unknown1c;         // Inferred role: unused here; original member name unknown.
};

// Inferred role: selector of an object class, the table ends with an entry without name; original name unknown.
struct unknown012 {
  const char *unknown00; // Inferred role: name of the selector; original member name unknown.
  void *unknown08;       // Inferred role: function; original member name unknown.
  int unknown10;         // Inferred role: length of the name; original member name unknown.
  int unknown14;         // Inferred role: unused here; original member name unknown.
};

// Inferred role: object class of the script VM; original name unknown.
struct unknown013 {
  const char *unknown00; // Inferred role: name of the object class; original member name unknown.
  void *unknown08;       // Inferred role: function; original member name unknown.
  unknown011 *unknown10; // Inferred role: properties; original member name unknown.
  unknown012 *unknown18; // Inferred role: selectors; original member name unknown.
};

extern "C" {

int vmPluginRegist(const char *mName, unknown009 *pPlugin);
int vmOCRegist(unknown013 *pOC);
void vmBuiltinOCRegist(unknown013 *pOC);
}