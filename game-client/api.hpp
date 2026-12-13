#pragma once
#include <json.hpp>
#define Rectangle WinRectangle
#define CloseWindow WinCloseWindow
#define ShowCursor WinShowCursor
#include <curl/curl.h>
#undef Rectangle
#undef CloseWindow
#undef ShowCursor
#undef DrawText
#include <future>
#include <random>
#include <string>
using J=nlohmann::json;
using std::string;
using std::to_string;
struct Reply {long status;J body;};
class Api {
 string token,refresh;
 string base=getenv("PQ_API")?getenv("PQ_API"):"http://127.0.0.1:3781/api/v1/";
 static size_t append(char* p,size_t n,size_t m,void* data){
  auto& s=*static_cast<string*>(data);
  if(s.size()+n*m>1000000)return 0;
  s.append(p,n*m);return n*m;
 }
 Reply send(string path,J b,string method,string key=""){
  string url=base+path,raw,payload=b.dump();
  auto c=curl_easy_init();
  if(!c)return {0,nullptr};
  auto headers=curl_slist_append(nullptr,"Content-Type: application/json");
  if(token.size())headers=curl_slist_append(headers,("Authorization: Bearer "+token).c_str());
  if(key.size())headers=curl_slist_append(headers,("Idempotency-Key: "+key).c_str());
  curl_easy_setopt(c,CURLOPT_URL,url.c_str());
  curl_easy_setopt(c,CURLOPT_HTTPHEADER,headers);
  curl_easy_setopt(c,CURLOPT_TIMEOUT_MS,4500L);
  curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,append);
  curl_easy_setopt(c,CURLOPT_WRITEDATA,&raw);
  if(method!="GET"){
   curl_easy_setopt(c,CURLOPT_POSTFIELDS,payload.c_str());
   curl_easy_setopt(c,CURLOPT_CUSTOMREQUEST,method.c_str());
  }
  long code=0;
  if(curl_easy_perform(c)==CURLE_OK)curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&code);
  curl_slist_free_all(headers);curl_easy_cleanup(c);
  auto result=J::parse(raw,nullptr,false);
  if(!result.is_object())return {0,nullptr};
  return {code,result};
 }
 public:
 Reply request(string path,J b,string method){
  string key;
  if(path.find("/action")!=string::npos&&b.value("op","")!="save"&&b.value("op","")!="tick"){
   std::random_device rd;
   for(int i=0;i<4;i++)key+=to_string(rd())+"-";
  }
  auto res=send(path,b,method,key);
  if(res.status==401&&refresh.size()&&path!="auth/login"){
   auto t=send("auth/refresh",{{"refresh",refresh}},"POST");
   if(t.status!=200)return t;
   token=t.body["data"]["access"];refresh=t.body["data"]["refresh"];
   res=send(path,b,method,key);
  }
  if(res.status==200&&path=="auth/login"){
   token=res.body["data"]["access"];refresh=res.body["data"]["refresh"];
  }
  if(path=="auth/logout"){token.clear();refresh.clear();}
  return res;
 }
};

#undef PlaySound

