#include <bits/stdc++.h>
#include <windows.h>
#include "check.h"
#include "banner.h"

using namespace std;

int main(){
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    #endif
    int mc=0;
    string vers,mods,accs;
    cout <<"CommandLauncher已启动\n";
    cout <<"启动自检中...\n";
    if (check_cURL()){
        cout<<"Error:自检失败，请下载curl.exe并放入此目录!\n";
        system("start https://curl.se/windows/");
        system("pause");
        return 0;
    }
    cout <<"自检成功...\n\n";
    Sleep(500);
    point_one:;
    if (!isfile("started.cml")){
        cout <<"这是你第一次使用启动器\n初始化中...\n";
        cout <<"请确保你已阅读并同意Minecraft EULA:(回复1代表你已阅读并同意)：\n";
        system("start https://www.minecraft.net/zh-hans/eula");
        cin >>mc;
        if(mc!=1){
            cout <<"抱歉，请同意后再打开启动器\n";
            system("pause");
            return 0;
        }
        system("curl -O https://uploads.strikinglycdn.com/files/c18dabf8-b647-414e-8284-b41c363a6176/cmcl.key?t=1767336664&id=4355743");
        checkFile("cmcl.key");
        system("curl -o jre-23.zip https://download.bell-sw.com/java/23.0.2+9/bellsoft-jre23.0.2+9-windows-amd64.zip");
        checkFile("jre-23.zip");
        system("ren cmcl.key cmcl.exe");
        system("tar -xf jre-23.zip");
        system("del jre-23.zip");
        system("echo yes > started.cml");
        cout <<"初始化成功！";
    }else{
        cout <<"检查文件中...\n";
        if((!isfile("jre-23.0.2\\bin\\java.exe")) or (!isfile("cmcl.exe"))){
            cout <<"缺失文件，重新初始化！";
            system("del started.cml");
            goto point_one;
        }
        cout <<"检测成功！";
    }
    system("cls");
    display_banner();
    cout <<"\nWelcome to CoMmanD Launcher!\n";
    system("set PATH=%PATH%;.\\jre-23.0.2\\bin");
    system("cmcl config javaPath .\\\\jre-23.0.2\\\\bin\\\\java.exe");
    Sleep(3000);
    main_menu:;
    system("cls");
    cout <<"\n欢迎使用CMLauncher,这是主菜单\n";
    cout <<"1.下载游戏\n2.启动游戏\n3.安装Mod\n4.账户管理\n5.关于启动器\n";
    cin >>mc;
    if(mc==1){
        system("cmcl config downloadSource 1");
        system("cmcl install --show=r");
        cout <<"\n请选择要下载的版本：";
        cin >>vers;
        system(("cmcl install "+vers+" --forge").c_str());
        cout <<endl;
        system("pause");
        goto main_menu;
    }else if(mc==2){
        cout <<"\n你所有的版本：\n";
        system("cmcl -l");
        cout <<"\n请输入要启动的版本：";
        cin >>vers;
        system(("cmcl "+vers).c_str());
        cout <<endl;
        system("pause");
        goto main_menu;
    }else if(mc==3){
        cout <<"\n输入需要下载的Mod：";
        cin >>mods;
        cout <<"正在搜索...\n";
        system(("cmcl mod --install --source=mr --name="+mods).c_str());
        cout <<endl;
        system("pause");
        goto main_menu;
    }else if(mc==4){
        cout <<"请选择需要的账户操作\n";
        cout <<"1.选择账户\n2.新建账户\n3.返回主菜单\n";
        cin >>mc;
        if (mc==1){
            system("cmcl account -l");
            cout <<"\n请选择要登录的账户（序号）:";
            cin>>accs;
            system(("cmcl account -3 "+accs).c_str());
        }
        else if(mc==2){
            system("cls");
            cout <<"1.离线登录\n2.微软登录\n3.回到主菜单\n请选择：";
            cin >>mc;
            if (mc==2){
                system("cmcl account --login=microsoft");
            }else if(mc==1){
                cout <<"请输入要登录的用户名:";
                cin >>accs;
                system(("cmcl account --login=offline --name="+accs).c_str());
            }else goto main_menu;
        }else goto main_menu;
        system("pause");
        goto main_menu;
    }else if(mc==5){
        cout <<endl;
        display_banner();
        cout <<"Command Launcher verison beta 0.1\n";
        cout <<"Made By SoftOSDev, Bilibili@急即及.\n";
        cout <<"Github: https://github.com/SoftOSDev/CommandLauncher\n\n";
        cout <<"Thanks To:\n";
        cout <<"  Console Minecraft Launcher: https://github.com/MrShieh-X/console-minecraft-launcher\n";
        cout <<"  cURL: https://curl.se/\n";
        cout <<"  Bell Software Java: https://bell-sw.com\n\n";
        system("pause");
        goto main_menu;
    }else goto main_menu;
    system("pause");
    return 0;
}
