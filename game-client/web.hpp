#pragma once
#include <emscripten.h>
#include <json.hpp>
#include <string>
using J=nlohmann::json;
using std::string;
using std::to_string;
struct Reply {int status;J body;};
EM_JS(void, browserSend,(const char* p,const char* b,const char* m),{
 const path=UTF8ToString(p), body=UTF8ToString(b), method=UTF8ToString(m);
 Module['answer']=null;
 const key=path.endsWith('/action')&&JSON.parse(body).op!=='tick'?crypto.randomUUID():"";
 async function send(path,method,body,key){
  const headers={'Content-Type':'application/json'};
  if(Module['access'])headers.Authorization='Bearer '+Module['access'];
  if(key)headers['Idempotency-Key']=key;
  const r=await fetch('/api/v1/'+path,{method,body:method==='GET'?undefined:body,headers,signal:AbortSignal.timeout(6000)});
  return {status:r.status,body:await r.json()};
 }
 function remember(data){Module['access']=data.access;Module['refresh']=data.refresh;}
 (async()=>{
  try{
   let answer=await send(path,method,body,key);
   if(answer.status===401&&Module['refresh']&&path!=='auth/login'){
    const token=await send('auth/refresh','POST',JSON.stringify({refresh:Module['refresh']}),"");
    if(token.status===200){remember(token.body.data);answer=await send(path,method,body,key);}
   }
   if(path==='auth/login'&&answer.status===200)remember(answer.body.data);
   if(path==='auth/logout'||answer.status===401)remember({});
   Module['answer']=JSON.stringify(answer);
  }catch(e){Module['answer']='{"status":0,"body":null}';}
 })();
});
EM_JS(char*,browserAnswer,(),{
 if(!Module['answer'])return 0;
 const text=Module['answer'];Module['answer']=null;
 const bytes=lengthBytesUTF8(text)+1,ptr=_malloc(bytes);
 stringToUTF8(text,ptr,bytes);
 return ptr;
});


