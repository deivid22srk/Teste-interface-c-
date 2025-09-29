# TesteCpp - Android App com Interface C/C++

Um aplicativo Android moderno que implementa uma interface totalmente nativa usando C/C++ com OpenGL ES 2.0.

## 📱 Características

- **Interface 100% C/C++**: Toda a renderização e lógica de interface implementada em C++
- **OpenGL ES 2.0**: Gráficos acelerados por hardware com shaders customizados
- **Animações Fluidas**: Efeitos visuais animados incluindo rotação, pulsação e gradientes
- **Botões Interativos**: 5 botões coloridos com feedback visual ao toque
- **Shaders Customizados**: Vertex e fragment shaders com efeitos de onda e brilho
- **Suporte Multi-Arquitetura**: Compilado para armeabi-v7a, arm64-v8a, x86, x86_64

## 🚀 Build Automático

O projeto usa GitHub Actions para compilação automática:

### Workflow Features:
- ✅ Build automático no push/PR
- ✅ Setup do Android NDK r25c
- ✅ Compilação Debug e Release
- ✅ Upload de APKs como artifacts
- ✅ Suporte para múltiplas arquiteturas

### Como usar:
1. Faça push para a branch `main` ou `capy/cap-1-715dcb2e`
2. O GitHub Actions automaticamente:
   - Configura o ambiente Android/NDK
   - Compila o projeto
   - Gera APKs Debug e Release
   - Disponibiliza os APKs como artifacts

## 🛠️ Estrutura Técnica

### Android (Java)
- `MainActivity.java`: Activity principal que carrega a biblioteca nativa
- `AndroidManifest.xml`: Configuração com OpenGL ES 2.0 e tela cheia

### C++ Nativo
- `main.cpp`: Interface JNI para comunicação Java ↔ C++
- `renderer.cpp/h`: Engine de renderização com OpenGL ES
- `shader.cpp/h`: Sistema de gerenciamento de shaders
- `CMakeLists.txt`: Configuração de build do NDK

### Recursos Visuais
- **Fundo Animado**: 12 triângulos rotativos com cores que mudam
- **Botões Coloridos**: Vermelho, Verde, Azul, Roxo e Laranja
- **Efeitos Shader**: Ondas vertex, gradientes e brilho fragment
- **Feedback Toque**: Escala e pulsação ao pressionar botões

## 📋 Requisitos

- **Android API 21+** (Android 5.0+)
- **OpenGL ES 2.0**
- **NDK r25c** (para build manual)
- **JDK 17**

## 🔧 Desenvolvimento Local

```bash
# Clone o repositório
git clone [repo-url]
cd Teste-interface-c-

# Build debug
./gradlew assembleDebug

# Build release
./gradlew assembleRelease

# Instalar no dispositivo
adb install app/build/outputs/apk/debug/app-debug.apk
```

## 🎮 Como Usar

1. Instale o APK no dispositivo Android
2. Abra o app (tela cheia, orientação landscape)
3. Toque nos botões coloridos para interagir
4. Observe as animações e efeitos visuais em tempo real

## 📊 Performance

- **60 FPS**: Renderização suave com VSync
- **Low Latency**: Resposta imediata ao toque
- **Memory Efficient**: Gerenciamento cuidadoso de recursos OpenGL
- **Multi-threaded**: Separação entre rendering thread e UI thread

## 🔄 CI/CD Pipeline

O pipeline do GitHub Actions executa:

1. **Checkout**: Clona o repositório com submódulos
2. **Java Setup**: Configura JDK 17 com cache Gradle
3. **NDK Setup**: Instala Android NDK r25c
4. **Build**: Executa `assembleDebug` e `assembleRelease`
5. **Artifacts**: Upload dos APKs gerados
6. **Verification**: Lista outputs e bibliotecas nativas

## 📁 Estrutura de Arquivos

```
├── .github/workflows/android.yml    # GitHub Actions
├── app/
│   ├── build.gradle                 # Configuração NDK
│   ├── proguard-rules.pro          # Regras ProGuard
│   └── src/main/
│       ├── AndroidManifest.xml     # Manifest da app
│       ├── java/com/example/testecpp/
│       │   └── MainActivity.java   # Activity principal
│       ├── cpp/                    # Código C++ nativo
│       │   ├── main.cpp           # Interface JNI
│       │   ├── renderer.cpp/h     # Engine OpenGL
│       │   ├── shader.cpp/h       # Sistema shaders
│       │   └── CMakeLists.txt     # Build nativo
│       └── res/                   # Recursos Android
├── build.gradle                   # Build raiz
├── settings.gradle               # Configurações projeto
└── gradlew                      # Gradle wrapper
```

---

**Desenvolvido com ❤️ usando C++, OpenGL ES e Android NDK**