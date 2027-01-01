#include "sub_function.h"
#include "lib.h"
int is_number(std::string s){
	if (s.empty()) return 0;
	int n=s.length();
	int dot_cnt = 0;
	for (int i=0;i<n;i++){
		if (s[i]=='.') dot_cnt++;
		else if (!isdigit(s[i])) return 0;
	}
	return (dot_cnt<2 && s[0]!='.');
}