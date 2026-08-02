#include "features/auth/AuthManager.h"
#include "features/profile/ProfileManager.h"
#include "features/friends/FriendManager.h"
#include "features/settings/SettingsManager.h"

int main() {
    AuthManager auth;
    auth.showSplashScreen();

    auth.registerUser("sv1@gmail.com", "123456", "sinhvien1");
    auth.registerUser("sv2@gmail.com", "123456", "sinhvien2");
    
    auth.loginGoogle("test_google@gmail.com"); 
    auth.logout();

    if (auth.login("sinhvien1", "123456")) {
        User* me = auth.getCurrentUser();

        ProfileManager profile(me);
        profile.updateProfile("Sinh Vien Ngheo", "http://link.to.avatar");
        profile.searchUser("sinhvien2", auth);

        FriendManager friends(me, auth);
        friends.sendFriendRequest("sinhvien2");
        
        friends.viewFriendsList();
        
        SettingsManager settings;
        settings.showSettingsScreen();
        settings.toggleDarkMode();

        auth.logout();
    }

    return 0;
}