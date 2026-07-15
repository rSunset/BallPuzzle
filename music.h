void MainMusic();
void ChargeMusic();

void ChargeMusic()
{
    mciSendString("open \"music\\option.mp3\" type mpegvideo alias option", NULL, 0, NULL);
    mciSendString("open \"music\\error.mp3\" type mpegvideo alias error", NULL, 0, NULL);
    mciSendString("open \"music\\pass.mp3\" type mpegvideo alias pass", NULL, 0, NULL);
    mciSendString("open \"music\\win.mp3\" type mpegvideo alias win", NULL, 0, NULL);
    mciSendString("open \"music\\pick.mp3\" type mpegvideo alias pick", NULL, 0, NULL);
    mciSendString("open \"music\\drop.mp3\" type mpegvideo alias drop", NULL, 0, NULL);
    mciSendString("open \"music\\bad.mp3\" type mpegvideo alias bad", NULL, 0, NULL);
    mciSendString("open \"music\\tower.mp3\" type mpegvideo alias tower", NULL, 0, NULL);
}
