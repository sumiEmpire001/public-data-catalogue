#pragma once
#include <array>
#include <cstddef>
#include <cstring>
namespace catalogue {
template<std::size_t N,std::size_t S=48> class FixedCatalogue {
 struct Item{char id[S]{};char title[S]{};char category[S]{};char license[S]{};bool used=false;};
 std::array<Item,N> items_{};
 static bool valid(const char* s){return s&&*s&&std::strlen(s)<S;}
 static bool copy(char (&dst)[S],const char* src){if(!valid(src))return false;std::strncpy(dst,src,S-1);dst[S-1]='\\0';return true;}
 public:
 bool add(const char* id,const char* title,const char* category,const char* license){
 if(!valid(id)||!valid(title)||!valid(category)||!valid(license))return false;
 for(const auto& x:items_)if(x.used&&std::strcmp(x.id,id)==0)return false;
 for(auto& x:items_)if(!x.used){if(!copy(x.id,id)||!copy(x.title,title)||!copy(x.category,category)||!copy(x.license,license))return false;x.used=true;return true;}
 return false;}
 const char* title_for(const char* id)const{if(!valid(id))return nullptr;for(const auto& x:items_)if(x.used&&std::strcmp(x.id,id)==0)return x.title;return nullptr;}
 std::size_t size()const{std::size_t n=0;for(const auto& x:items_)if(x.used)++n;return n;}
 void clear(){for(auto& x:items_)x.used=false;}
};
}