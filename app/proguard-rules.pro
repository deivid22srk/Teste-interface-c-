# Add project specific ProGuard rules here.
# You can control the set of applied configuration files using the
# proguardFiles setting in build.gradle.

# Keep native methods
-keepclasseswithmembernames class * {
    native <methods>;
}

# Keep MainActivity and its native methods
-keep class com.example.testecpp.MainActivity {
    native <methods>;
    *;
}

# Keep OpenGL related classes
-keep class javax.microedition.khronos.** { *; }
-keep class android.opengl.** { *; }

# Keep standard Android classes
-keep public class * extends android.app.Activity
-keep public class * extends android.app.Application
-keep public class * extends android.app.Service
-keep public class * extends android.content.BroadcastReceiver
-keep public class * extends android.content.ContentProvider
-keep public class * extends android.view.View

# Avoid warnings
-dontwarn javax.microedition.khronos.**
-dontwarn android.opengl.**