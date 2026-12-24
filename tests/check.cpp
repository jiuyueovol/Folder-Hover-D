#include "../src/folder-hover-d.wh.cpp"
#include <cassert>
#include <filesystem>
#include <thread>
static void TestIndex(){
    std::wstring name=LR"(\\.\pipe\FolderHoverD-Test-)"+std::to_wstring(GetCurrentProcessId());
    ULONGLONG bytes=0;
    assert(!IndexEstimate(L"C:\\Demo",bytes,name.c_str()));
    HANDLE server=CreateNamedPipeW(name.c_str(),PIPE_ACCESS_DUPLEX|FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_BYTE|PIPE_REJECT_REMOTE_CLIENTS,1,1024,1024,1000,nullptr);
    assert(server!=INVALID_HANDLE_VALUE);
    std::thread responder([&]{
        assert(ConnectNamedPipe(server,nullptr)||GetLastError()==ERROR_PIPE_CONNECTED);
        DWORD req[2],n;
        assert(ReadFile(server,req,8,&n,nullptr)&&n==8&&req[0]==18&&req[1]==7);
        char buf[8]={};
        assert(ReadFile(server,buf,7,&n,nullptr)&&n==7&&!strcmp(buf,"C:\\Demo"));
        DWORD reply[]={200,8,1234,0};
        assert(WriteFile(server,reply,sizeof(reply),&n,nullptr));
        FlushFileBuffers(server);
    });
    assert(IndexEstimate(L"C:\\Demo",bytes,name.c_str()) && bytes==1234);
    responder.join();CloseHandle(server);
}
namespace fs=std::filesystem;
static SizeResult scan(std::wstring dir,bool expired=false){
    auto g=g_sizeGen.load();
    if(expired) SizeThread(new SizeJob{dir,g,0});
    else StartFolderSize(dir);
    MSG m{};
    for(int i=0;i<1200;i++){
        if(PeekMessageW(&m,g_msgWnd,WM_APP_SIZEDONE,WM_APP_SIZEDONE,PM_REMOVE)){
            std::unique_ptr<SizeResult> result((SizeResult*)m.lParam);
            if(result->progress || result->gen!=g_sizeGen.load()) continue;
            return *result;
        }
        Sleep(10);
    }
    abort();
}
static void render(const char* file){
    auto& c=*g_card;
    int w=(int)(c.cardW+2*c.margin),h=(int)(c.cardH+2*c.margin);
    HDC mem=CreateCompatibleDC(nullptr);
    BITMAPINFO bi={};bi.bmiHeader={sizeof(BITMAPINFOHEADER),w,-h,1,32,BI_RGB};
    void* bits=nullptr;
    auto dib=CreateDIBSection(mem,&bi,DIB_RGB_COLORS,&bits,nullptr,0);
    assert(dib);auto old=SelectObject(mem,dib);RECT rc={0,0,w,h};
    assert(SUCCEEDED(g_rt->BindDC(mem,&rc)));
    g_rt->BeginDraw();DrawCard(g_rt,true);assert(SUCCEEDED(g_rt->EndDraw()));
    GdiFlush();
    if (strstr(file,"photos.raw") || strstr(file,"mix.raw")) {
        auto pixels=static_cast<const DWORD*>(bits);
        for (DWORD rgb : {0xD56A32u, 0x3778D4u}) {
            bool ring=false, key=false;
            for(int y=0;y<h;y++) for(int x=0;x<w;x++)
                if(pixels[y*w+x]==(0xff000000u|rgb)){
                    if(x>=50 && x<250) ring=true;
                    if(x>=275 && x<305) key=true;
                }
            bool expected=rgb==0xD56A32u || strstr(file,"mix.raw");
            assert(ring==expected && key==expected);
        }
    }
    auto f=fopen(file,"wb");assert(f);fwrite(&w,4,1,f);fwrite(&h,4,1,f);fwrite(bits,4,w*h,f);fclose(f);
    SelectObject(mem,old);DeleteObject(dib);DeleteDC(mem);
}
int wmain(){
    TestIndex();
    assert(ShareLabel(0,0)==L"0%" && ShareLabel(1,1)==L"100%");
    assert(ShareLabel(999,1000)==L">99%" && ShareLabel(1,1000)==L"<1%");
    assert(ShareLabel(5,1000)==L"<1%" && ShareLabel(1,100)==L"1%");
    assert(ShareLabel(3,20)==L"15%" && ShareLabel(17,20)==L"85%");
    assert(ShareLabel(1,8)==L"12.5%");
    assert(ShareLabel(1ULL<<40,1ULL<<41)==L"50%");
    assert(Category(L"a.aac")==3 && Category(L"App.EXE")==6);
    cfg[L"cacheSeconds"]=L"15";cfg[L"maxRows"]=L"8";
    CoInitialize(nullptr);LoadSettings();BuildPalette();g_card.emplace();
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,&g_d2d);
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),reinterpret_cast<IUnknown**>(&g_dw));
    RecreateRenderTarget();assert(g_rt);
    g_msgWnd=CreateWindowExW(0,L"STATIC",L"",0,0,0,0,0,HWND_MESSAGE,nullptr,nullptr,nullptr);
    assert(g_msgWnd);
    auto dir=fs::absolute(L"build/figma").wstring();
    auto r=scan(dir);assert(!r.partial && r.bytes==4160000 && r.bins[0]==2496000 && r.bins[1]==1040000 && r.bins[5]==624000);
    assert(scan(dir,true).partial);assert(scan(dir+L"\\missing").partial);
    auto empty=scan(dir+L"\\logs");assert(!empty.partial && !empty.bytes);
    assert(Category(L"demo.Mp4")==2 && Category(L"图.ZIP")==4 && Category(L"data")==7 && Category(L"x.TXT.JPG")==0);
    CPtr<IShellItem2> item;
    assert(SUCCEEDED(SHCreateItemFromParsingName(dir.c_str(),nullptr,IID_PPV_ARGS(&item))));
    assert(BuildCard(item,192) && g_card->chart);
    assert(Category(L"a.NEF")==0 && Category(L"a.m2ts")==2 && Category(L"sample.ps1")==5);
    assert(r.info.ok && r.info.dirs==3 && r.info.files==2 && r.watch);
    r=scan(dir);
    Remember(dir,r);
    Sleep(40);
    assert(UseCache(dir) && g_card->result.bytes==4160000);
    auto file=dir+L"\\scripts\\change.md";
    auto fp=_wfopen(file.c_str(),L"wbx");assert(fp);fputs("abc",fp);fclose(fp);
    assert(WaitForSingleObject(r.watch.get(),2000)==WAIT_OBJECT_0 && !UseCache(dir));
    auto changed=scan(dir);assert(changed.bytes==4160003);
    fs::remove(file);
    assert(BuildCard(item,192));
    SizeResult many{};many.bytes=800;many.bins.fill(100);
    ApplyResult(many);assert(g_card->chartHeight()==246);
    render("build/eight.raw");
    g_set.lang=0;g_set.limit=3;ApplyResult(many);assert(g_card->chartHeight()==116);
    render("build/english.raw");LoadSettings();
    assert(BuildCard(item,192));
    g_card->result=r;g_card->ready=true;render("build/d.raw");
    g_card->result.partial=true;render("build/partial.raw");
    g_card->result=empty;render("build/empty.raw");
    g_card->result.bytes=150*1048576;g_card->result.bins[0]=150*1048576;
    render("build/photos.raw");
    g_card->result.bins[0]=75707187;g_card->result.bins[2]=426*1048576;
    g_card->result.bytes=g_card->result.bins[0]+g_card->result.bins[2];
    render("build/mix.raw");
    cfg[L"chart"]=L"false";assert(BuildCard(item,96)&&!g_card->chart&&g_card->sizeRow>=0);
    auto stress=fs::absolute(L"build/stress"+std::to_wstring(GetTickCount64())).wstring();
    fs::create_directories(stress);
    for(int i=0;i<2048;i++){
        auto f=_wfopen((stress+L"\\"+std::to_wstring(i)+L".md").c_str(),L"wbx");
        assert(f);fputs("x",f);fclose(f);
    }
    auto start=GetTickCount64(); auto bulk=scan(stress);
    assert(!bulk.partial && bulk.bytes==2048 && bulk.bins[1]==2048);
    auto cold=GetTickCount64()-start;
    Remember(stress,bulk);start=GetTickCount64();
    for(int i=0;i<100;i++)assert(UseCache(stress));
    printf("2048 files: cold %llu ms, 100 cached layouts %llu ms\n",cold,GetTickCount64()-start);
    for(int i=0;i<50;i++){StartFolderSize(stress);assert(g_sizeThreads.size()<=2);}
    CancelFolderSize(true);assert(!pending && g_sizeThreads.empty());
    MSG msg{};while(PeekMessageW(&msg,g_msgWnd,WM_APP_SIZEDONE,WM_APP_SIZEDONE,PM_REMOVE))
        delete reinterpret_cast<SizeResult*>(msg.lParam);
    cache.clear();DestroyWindow(g_msgWnd);g_card.reset();
    puts("PASS: breakdown, uppercase, nested, timeout, missing, empty, render, fallback");
}

