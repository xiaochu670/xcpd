
//微验网络验证//
//如果是AIDE编译jni，请将原main.cpp删除，将此注入好的文件改成main.cpp
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <dirent.h>
#include <pthread.h>
#include <fstream>
#include <string.h>
#include <time.h>
#include <malloc.h>
#include <iostream>
#include <fstream>
#include "res/weiyan.h"
#include "res/cJSON.h"
#include "res/cJSON.c"
#include "res/Encrypt.h"
#include<iostream>
#include<ctime>
using namespace std;

#include <stdio.h>
char *登录信息 = "null";

bool 登录=true;
bool 窗口1=false;
int 密码id=1;
 const static char *_wyHost = "wy.llua.cn";
	const static char *_wyAppid = "20177";	
	const static char *_wyAppkey = "7g3Jr5j6g5OOq75T";
	const static char *_wyRc4key = "4cbc23b2704085074638aff8612e286b";
char 输入内容[32] = "卡密";
char 卡密内容[32] = "";
std::string 输入法; 
char 卡密内容1[32] = "";
std::string 输入法1; 
char *登录内容="无";
char *公告内容获取="获取中...";
void 输入密码(char*a,int b){
	if (b==1){
	输入法+=a;
	strcpy(卡密内容,输入法.c_str());
	}else if(密码id==2){
	输入法1+=a;
	strcpy(卡密内容1,输入法1.c_str());	
	}
}

	// 以上信息勿动		
	// 机器码路径
//const static char *_kmPath = "/data/user/0/com.sofunny.Sausage/.Hkm";
//const static char *_imeiPath = "/data/user/0/com.sofunny.Sausage/.Himei";
char _kmPath[100];
char _imeiPath[100];
const char *路径d1="/data/user/0/com.sofunny.Sausage/.Himei";
const char *路径d2="/data/user/0/com.sofunny.Sausage/.Hkm";



char* GetServerValue(char* _name){
    // 时间戳
    time_t currentTimet = time(NULL);
    int currentTime = time(&currentTimet);
    // 合并数据
    char value[128];
    char sign[255];
    char data[255];
    char* lydcja_ = _name;
    sprintf(value, ("%s"), lydcja_);
    sprintf(sign, ("kami=%s&markcode=%s&t=%d&%s"),"45751","imhowepmdrcqurmfzjsv" , currentTime, _wyAppkey);

    // MD5验证签名
    char *aaa = sign;
    unsigned char *bbb = (unsigned char *)aaa;
    MD5_CTX md5c;
    MD5Init(&md5c);
    unsigned char decrypt[16];
    MD5Update(&md5c, bbb, strlen((char *)bbb));
    MD5Final(&md5c, decrypt);
    char lkey[64] = {0};
    for (int i = 0; i < 16; i++) {
        sprintf(&lkey[i * 2], ("%02x"), decrypt[i]);
    }

    // RC4加密
    sprintf(data, ("kami=%s&markcode=%s&t=%d&sign=%s&value=%s"), "45751", "imhowepmdrcqurmfzjsv", currentTime, lkey, value);
    char *dataa = Encrypt(data, _wyRc4key);

    // 合并数据
    char cs[255];
    sprintf(cs, ("&data=%s"), dataa);

    char url[255];
    sprintf(url, ("api/?id=getvalue&app=%s"), _wyAppid);

    // 提交数据
    char *tijiao = httppost(_wyHost, url, cs);

    // 处理httppost返回的空值情况
    if (!tijiao) {
        free(dataa);
        return ("获取失败1");
    }

    // RC4解密
    char *tijiaoo = Decrypt(tijiao, _wyRc4key);

    // 解析JSON
    cJSON *cjson = cJSON_Parse(tijiaoo);
    if (!cjson) {
        free(tijiao);
        free(dataa);
        free(tijiaoo);
        return ("获取失败2");
    }

    int _code = cJSON_GetObjectItem(cjson, ("code"))->valueint;
    cJSON*  login_msg = cJSON_GetObjectItem(cjson, ("msg"));
    if(_code == 200) {
        cJSON *ServerValue = login_msg ? cJSON_GetObjectItem(login_msg, ("msg")) : nullptr;
        char *_res = ServerValue ? ServerValue->valuestring : 0;

        // 释放资源
        cJSON_Delete(cjson);
        free(tijiao);
        free(dataa);
        free(tijiaoo);
        return _res;
    }
    return ("获取失败3");
}

