#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <map>
#include <ctime>
#include <algorithm>

using namespace std;

enum NodeType { ALBUM, FOTO };

// kelas node
class TreeNode {
public:
    string id;
    string nama;
    NodeType type;
    time_t tanggalBuat;
    TreeNode* parent;
    vector<TreeNode*> children;
    
    TreeNode(string id, string nama, NodeType type) 
        : id(id), nama(nama), type(type), parent(nullptr) {
        tanggalBuat = time(0);
    }
    
    virtual ~TreeNode() {}
    
    virtual void tampilkan() const = 0;
    virtual void tampilkanDetail() const = 0;
    
    void tambahChild(TreeNode* child) {
        child->parent = this;
        children.push_back(child);
    }
    
    void hapusChild(TreeNode* child) {
        for (auto it = children.begin(); it != children.end(); ++it) {
            if (*it == child) {
                children.erase(it);
                break;
            }
        }
    }
};

// kelas album
class AlbumNode : public TreeNode {
public:
    string deskripsi;
    
    AlbumNode(string id, string nama)
        : TreeNode(id, nama, ALBUM) {}
    
    void tampilkan() const override {
        cout << "[Album] " << nama;
        cout << " (" << children.size() << " item)";
    }
    
    void tampilkanDetail() const override {
        cout << "\n=== DETAIL ALBUM ===" << endl;
        cout << "Nama: " << nama << endl;
        cout << "ID: " << id << endl;
        cout << "Jumlah item: " << children.size() << endl;
        
        int fotoCount = 0, albumCount = 0;
        for (auto child : children) {
            if (child->type == FOTO) fotoCount++;
            else albumCount++;
        }
        cout << "  - Foto: " << fotoCount << endl;
        cout << "  - Sub-album: " << albumCount << endl;
        
        char buffer[20];
        strftime(buffer, 20, "%d/%m/%Y", localtime(&tanggalBuat));
        cout << "Dibuat: " << buffer << endl;
    }
};

// kelas foto
class FotoNode : public TreeNode {
public:
    string path;
    int ukuran;
    bool favorit;
    vector<string> tags;
    
    FotoNode(string id, string nama, string path)
        : TreeNode(id, nama, FOTO), path(path), ukuran(0), favorit(false) {}
    
    void toggleFavorit() {
        favorit = !favorit;
    }
    
    void tambahTag(const string& tag) {
        for (const string& existingTag : tags) {
            if (existingTag == tag) return;
        }
        tags.push_back(tag);
    }
    
    bool hapusTag(const string& tag) {
        for (auto it = tags.begin(); it != tags.end(); ++it) {
            if (*it == tag) {
                tags.erase(it);
                return true;
            }
        }
        return false;
    }
    
    void tampilkan() const override {
        cout << (favorit ? "[⭐] " : "[Foto] ");
        cout << nama;
        if (ukuran > 0) {
            cout << " (" << ukuran << "KB)";
        }
        if (!tags.empty()) {
            cout << " [Tags: ";
            for (size_t i = 0; i < tags.size(); i++) {
                cout << tags[i];
                if (i < tags.size() - 1) cout << ", ";
            }
            cout << "]";
        }
    }
    
    void tampilkanDetail() const override {
        cout << "\n=== DETAIL FOTO ===" << endl;
        cout << "Nama: " << nama << endl;
        cout << "ID: " << id << endl;
        cout << "Path: " << path << endl;
        
        if (ukuran > 0) {
            cout << "Ukuran: " << ukuran << " KB" << endl;
        }
        
        cout << "Status: " << (favorit ? "FAVORIT" : "Biasa") << endl;
        
        cout << "Tags: ";
        if (tags.empty()) {
            cout << "Tidak ada tag" << endl;
        } else {
            for (size_t i = 0; i < tags.size(); i++) {
                cout << "#" << tags[i];
                if (i < tags.size() - 1) cout << ", ";
            }
            cout << endl;
        }
        
        char buffer[20];
        strftime(buffer, 20, "%d/%m/%Y", localtime(&tanggalBuat));
        cout << "Diunggah: " << buffer << endl;
    }
};

// kelas galeri
class GaleriHP {
private:
    TreeNode* root;
    map<string, TreeNode*> semuaNode;
    
    vector<TreeNode*> BFS(TreeNode* start) {
        vector<TreeNode*> hasil;
        if (!start) return hasil;
        
        queue<TreeNode*> q;
        map<TreeNode*, bool> visited;
        
        q.push(start);
        visited[start] = true;
        
        while (!q.empty()) {
            TreeNode* current = q.front();
            q.pop();
            hasil.push_back(current);
            
            for (TreeNode* child : current->children) {
                if (!visited[child]) {
                    visited[child] = true;
                    q.push(child);
                }
            }
        }
        
        return hasil;
    }
    
public:
    GaleriHP() {
        root = new AlbumNode("root", "Galeri HP");
        semuaNode["root"] = root;
    }
    
    ~GaleriHP() {
        hapusSemua(root);
    }
    
    void hapusSemua(TreeNode* node) {
        if (!node) return;
        
        for (TreeNode* child : node->children) {
            hapusSemua(child);
        }
        
        delete node;
    }
    
    bool buatAlbum(string parentId, string albumId, string nama) {
        if (semuaNode.find(albumId) != semuaNode.end()) {
            cout << "Error: ID sudah digunakan" << endl;
            return false;
        }
        
        TreeNode* parent = semuaNode[parentId];
        if (!parent) {
            cout << "Error: Album induk tidak ditemukan" << endl;
            return false;
        }
        
        AlbumNode* albumBaru = new AlbumNode(albumId, nama);
        parent->tambahChild(albumBaru);
        semuaNode[albumId] = albumBaru;
        
        cout << "Sukses: Album '" << nama << "' dibuat" << endl;
        return true;
    }
    
    bool tambahFoto(string albumId, string fotoId, string nama, string path = "") {
        if (semuaNode.find(fotoId) != semuaNode.end()) {
            cout << "Error: ID foto sudah ada" << endl;
            return false;
        }
        
        TreeNode* album = semuaNode[albumId];
        if (!album || album->type != ALBUM) {
            cout << "Error: Album tidak ditemukan" << endl;
            return false;
        }
        
        if (path.empty()) {
            path = "DCIM/Camera/" + nama + ".jpg";
        }
        
        FotoNode* fotoBaru = new FotoNode(fotoId, nama, path);
        fotoBaru->ukuran = 100 + (rand() % 4901);
        
        album->tambahChild(fotoBaru);
        semuaNode[fotoId] = fotoBaru;
        
        cout << "Sukses: Foto '" << nama << "' ditambahkan" << endl;
        return true;
    }
    
    bool hapusItem(string itemId) {
        if (itemId == "root") {
            cout << "Error: Tidak bisa hapus galeri utama" << endl;
            return false;
        }
        
        TreeNode* item = semuaNode[itemId];
        if (!item) {
            cout << "Error: Item tidak ditemukan" << endl;
            return false;
        }
        
        TreeNode* parent = item->parent;
        if (parent) {
            parent->hapusChild(item);
        }
        
        vector<TreeNode*> untukDihapus = BFS(item);
        for (TreeNode* node : untukDihapus) {
            semuaNode.erase(node->id);
            delete node;
        }
        
        cout << "Sukses: Item dihapus" << endl;
        return true;
    }
    
    TreeNode* cariItem(string keyword) {
        vector<TreeNode*> semua = BFS(root);
        
        for (TreeNode* node : semua) {
            if (node->nama.find(keyword) != string::npos) {
                return node;
            }
        }
        
        return nullptr;
    }
    
    bool toggleFavorit(string fotoId) {
        TreeNode* node = semuaNode[fotoId];
        if (!node || node->type != FOTO) {
            cout << "Error: Foto tidak ditemukan" << endl;
            return false;
        }
        
        FotoNode* foto = (FotoNode*)node;
        foto->toggleFavorit();
        
        cout << "Sukses: Foto " << (foto->favorit ? "ditandai favorit" : "dihapus dari favorit") << endl;
        return true;
    }
    
    vector<FotoNode*> getFavorit() {
        vector<FotoNode*> favoritList;
        vector<TreeNode*> semua = BFS(root);
        
        for (TreeNode* node : semua) {
            if (node->type == FOTO) {
                FotoNode* foto = (FotoNode*)node;
                if (foto->favorit) {
                    favoritList.push_back(foto);
                }
            }
        }
        
        return favoritList;
    }
    
    void tampilkanStruktur() {
        cout << "\n=== STRUKTUR GALERI ===" << endl;
        
        if (root->children.empty()) {
            cout << "Galeri kosong. Buat album/foto dulu!" << endl;
            return;
        }
        
        vector<TreeNode*> bfsOrder = BFS(root);
        
        for (TreeNode* node : bfsOrder) {
            int level = 0;
            TreeNode* temp = node;
            while (temp->parent) {
                level++;
                temp = temp->parent;
            }
            
            for (int i = 0; i < level; i++) {
                if (i == level - 1) cout << "|-- ";
                else cout << "    ";
            }
            
            node->tampilkan();
            cout << endl;
        }
        
        cout << "\nTotal: " << bfsOrder.size() << " item" << endl;
    }
    
    void tampilkanIsiAlbum(string albumId) {
        TreeNode* album = semuaNode[albumId];
        if (!album || album->type != ALBUM) {
            cout << "Error: Album tidak ditemukan" << endl;
            return;
        }
        
        AlbumNode* albumNode = (AlbumNode*)album;
        albumNode->tampilkanDetail();
        
        if (album->children.empty()) {
            cout << "\nAlbum ini kosong!" << endl;
            return;
        }
        
        cout << "\n=== DAFTAR ISI ===" << endl;
        int no = 1;
        for (TreeNode* child : album->children) {
            cout << no++ << ". ";
            child->tampilkan();
            cout << endl;
        }
        
        char pilihan;
        cout << "\nLihat detail foto? (y/n): ";
        cin >> pilihan;
        cin.ignore();
        
        if (pilihan == 'y' || pilihan == 'Y') {
            int fotoNo;
            cout << "Nomor foto yang ingin dilihat: ";
            cin >> fotoNo;
            cin.ignore();
            
            if (fotoNo >= 1 && fotoNo <= album->children.size()) {
                TreeNode* selected = album->children[fotoNo - 1];
                if (selected->type == FOTO) {
                    selected->tampilkanDetail();
                } else {
                    cout << "Ini bukan foto, melainkan album" << endl;
                }
            } else {
                cout << "Nomor tidak valid!" << endl;
            }
        }
    }
    
    void lihatDetailFoto(string fotoId) {
        TreeNode* node = semuaNode[fotoId];
        if (!node || node->type != FOTO) {
            cout << "Error: Foto tidak ditemukan" << endl;
            return;
        }
        
        FotoNode* foto = (FotoNode*)node;
        foto->tampilkanDetail();
    }
    
    void tampilkanStatistik() {
        vector<TreeNode*> semua = BFS(root);
        
        int totalAlbum = 0;
        int totalFoto = 0;
        int totalFavorit = 0;
        int totalSize = 0;
        int totalTag = 0;
        int fotoBertag = 0;
        
        for (TreeNode* node : semua) {
            if (node->type == ALBUM) {
                totalAlbum++;
            } else if (node->type == FOTO) {
                totalFoto++;
                FotoNode* foto = (FotoNode*)node;
                if (foto->favorit) totalFavorit++;
                totalSize += foto->ukuran;
                
                totalTag += foto->tags.size();
                if (!foto->tags.empty()) {
                    fotoBertag++;
                }
            }
        }
        
        cout << "\n=== STATISTIK ===" << endl;
        cout << "Total Album: " << totalAlbum << endl;
        cout << "Total Foto: " << totalFoto << endl;
        cout << "Foto Favorit: " << totalFavorit << endl;
        cout << "Foto dengan Tag: " << fotoBertag << endl;
        cout << "Total Tag: " << totalTag << endl;
        cout << "Total Ukuran: " << totalSize << " KB (" 
             << totalSize/1024 << " MB)" << endl;
        cout << "Total Node: " << semua.size() << endl;
        
        if (totalTag > 0) {
            cout << "\n=== TAG POPULER ===" << endl;
            vector<string> semuaTag = getSemuaTag();
            
            vector<pair<string, int>> tagCount;
            for (const string& tag : semuaTag) {
                vector<FotoNode*> fotoDenganTag = cariFotoDenganTag(tag);
                tagCount.push_back(make_pair(tag, fotoDenganTag.size()));
            }
            
            for (size_t i = 0; i < tagCount.size(); i++) {
                for (size_t j = 0; j < tagCount.size() - i - 1; j++) {
                    if (tagCount[j].second < tagCount[j+1].second) {
                        swap(tagCount[j], tagCount[j+1]);
                    }
                }
            }
            
            int limit = min(5, (int)tagCount.size());
            for (int i = 0; i < limit; i++) {
                cout << i+1 << ". #" << tagCount[i].first 
                     << " (" << tagCount[i].second << " foto)" << endl;
            }
        }
    }
    
    void tampilkanSemuaFoto() {
        vector<TreeNode*> semua = BFS(root);
        
        cout << "\n=== SEMUA FOTO DI GALERI ===" << endl;
        
        int fotoCount = 0;
        for (TreeNode* node : semua) {
            if (node->type == FOTO) {
                fotoCount++;
                cout << fotoCount << ". ";
                node->tampilkan();
                cout << endl;
            }
        }
        
        if (fotoCount == 0) {
            cout << "Belum ada foto di galeri" << endl;
        } else {
            cout << "\nTotal: " << fotoCount << " foto" << endl;
            
            char pilihan;
            cout << "\nLihat detail foto? (y/n): ";
            cin >> pilihan;
            cin.ignore();
            
            if (pilihan == 'y' || pilihan == 'Y') {
                int fotoNo;
                cout << "Nomor foto yang ingin dilihat: ";
                cin >> fotoNo;
                cin.ignore();
                
                int current = 0;
                for (TreeNode* node : semua) {
                    if (node->type == FOTO) {
                        current++;
                        if (current == fotoNo) {
                            node->tampilkanDetail();
                            break;
                        }
                    }
                }
            }
        }
    }
    
    bool apakahAda(string id) {
        return semuaNode.find(id) != semuaNode.end();
    }
    
    vector<AlbumNode*> getDaftarAlbum() {
        vector<AlbumNode*> albumList;
        vector<TreeNode*> semua = BFS(root);
        
        for (TreeNode* node : semua) {
            if (node->type == ALBUM && node->id != "root") {
                albumList.push_back((AlbumNode*)node);
            }
        }
        
        return albumList;
    }
    
    // Fitur Tag
    bool tambahTagKeFoto(string fotoId, string tag) {
        TreeNode* node = semuaNode[fotoId];
        if (!node || node->type != FOTO) {
            cout << "Error: Foto tidak ditemukan" << endl;
            return false;
        }
        
        FotoNode* foto = (FotoNode*)node;
        foto->tambahTag(tag);
        
        cout << "Sukses: Tag '" << tag << "' ditambahkan ke foto '" 
             << foto->nama << "'" << endl;
        return true;
    }
    
    bool hapusTagDariFoto(string fotoId, string tag) {
        TreeNode* node = semuaNode[fotoId];
        if (!node || node->type != FOTO) {
            cout << "Error: Foto tidak ditemukan" << endl;
            return false;
        }
        
        FotoNode* foto = (FotoNode*)node;
        if (foto->hapusTag(tag)) {
            cout << "Sukses: Tag '" << tag << "' dihapus dari foto '" 
                 << foto->nama << "'" << endl;
            return true;
        } else {
            cout << "Error: Tag tidak ditemukan pada foto ini" << endl;
            return false;
        }
    }
    
    vector<FotoNode*> cariFotoDenganTag(string tag) {
        vector<FotoNode*> hasil;
        vector<TreeNode*> semua = BFS(root);
        
        for (TreeNode* node : semua) {
            if (node->type == FOTO) {
                FotoNode* foto = (FotoNode*)node;
                for (const string& fotoTag : foto->tags) {
                    if (fotoTag == tag) {
                        hasil.push_back(foto);
                        break;
                    }
                }
            }
        }
        
        return hasil;
    }
    
    vector<string> getSemuaTag() {
        vector<string> semuaTag;
        vector<TreeNode*> semua = BFS(root);
        
        for (TreeNode* node : semua) {
            if (node->type == FOTO) {
                FotoNode* foto = (FotoNode*)node;
                for (const string& tag : foto->tags) {
                    bool sudahAda = false;
                    for (const string& existingTag : semuaTag) {
                        if (existingTag == tag) {
                            sudahAda = true;
                            break;
                        }
                    }
                    if (!sudahAda) {
                        semuaTag.push_back(tag);
                    }
                }
            }
        }
        
        return semuaTag;
    }
    
    void tampilkanFotoDenganTag(string tag) {
        cout << "\n=== FOTO DENGAN TAG: #" << tag << " ===" << endl;
        
        vector<FotoNode*> fotoBertag = cariFotoDenganTag(tag);
        
        if (fotoBertag.empty()) {
            cout << "Tidak ada foto dengan tag #" << tag << endl;
        } else {
            for (size_t i = 0; i < fotoBertag.size(); i++) {
                cout << i+1 << ". ";
                fotoBertag[i]->tampilkan();
                cout << endl;
            }
            cout << "\nTotal: " << fotoBertag.size() << " foto" << endl;
            
            char pilihan;
            cout << "\nLihat detail foto? (y/n): ";
            cin >> pilihan;
            cin.ignore();
            
            if (pilihan == 'y' || pilihan == 'Y') {
                int fotoNo;
                cout << "Nomor foto yang ingin dilihat: ";
                cin >> fotoNo;
                cin.ignore();
                
                if (fotoNo >= 1 && fotoNo <= fotoBertag.size()) {
                    fotoBertag[fotoNo - 1]->tampilkanDetail();
                } else {
                    cout << "Nomor tidak valid!" << endl;
                }
            }
        }
    }
};

// menu utama
void tampilkanMenu() {
    cout << "\n=== MENU GALERI FOTO ===" << endl;
    cout << "1. Buat Album" << endl;
    cout << "2. Tambah Foto" << endl;
    cout << "3. Hapus Item" << endl;
    cout << "4. Toggle Favorit" << endl;
    cout << "5. Cari Item (berdasarkan nama)" << endl;
    cout << "6. Lihat Foto Favorit" << endl;
    cout << "7. Lihat Struktur Galeri" << endl;
    cout << "8. Lihat Isi Album + Foto" << endl;
    cout << "9. Lihat Semua Foto" << endl;
    cout << "10. Lihat Statistik" << endl;
    cout << "11. Lihat Daftar Album" << endl;
    cout << "12. Tambah Tag ke Foto" << endl;
    cout << "13. Hapus Tag dari Foto" << endl;
    cout << "14. Cari Foto Berdasarkan Tag" << endl;
    cout << "15. Lihat Semua Tag" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilihan: ";
}

void tungguEnter() {
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.ignore();
    cin.get();
}

int main() {
    GaleriHP galeri;
    srand(time(0));
    
    cout << "=== GALERI FOTO HP ===" << endl;
    cout << "Tree + BFS + Adjacency List" << endl;
    cout << "Fitur Tag Foto Tersedia!" << endl;
    cout << "Mulai dengan galeri kosong" << endl;
    
    int pilihan;
    
    do {
        tampilkanMenu();
        cin >> pilihan;
        cin.ignore();
        
        switch(pilihan) {
            case 1: { // Buat Album
                string parentId, albumId, nama;
                cout << "\n--- BUAT ALBUM ---" << endl;
                cout << "Nama Album: ";
                getline(cin, nama);
                cout << "ID Album: ";
                getline(cin, albumId);
                cout << "Parent ID (root untuk galeri utama): ";
                getline(cin, parentId);
                
                if (parentId.empty()) parentId = "root";
                galeri.buatAlbum(parentId, albumId, nama);
                break;
            }
                
            case 2: { // Tambah Foto
                string albumId, fotoId, nama, path;
                cout << "\n--- TAMBAH FOTO ---" << endl;
                
                vector<AlbumNode*> albums = galeri.getDaftarAlbum();
                if (!albums.empty()) {
                    cout << "Album yang tersedia:" << endl;
                    for (auto album : albums) {
                        cout << "- " << album->nama << " (ID: " << album->id << ")" << endl;
                    }
                }
                
                cout << "\nNama Foto: ";
                getline(cin, nama);
                cout << "ID Foto: ";
                getline(cin, fotoId);
                cout << "Album ID: ";
                getline(cin, albumId);
                
                galeri.tambahFoto(albumId, fotoId, nama, path);
                break;
            }
                
            case 3: { // Hapus Item
                string itemId;
                cout << "\n--- HAPUS ITEM ---" << endl;
                cout << "ID Item: ";
                getline(cin, itemId);
                
                galeri.hapusItem(itemId);
                break;
            }
                
            case 4: { // Toggle Favorit
                string fotoId;
                cout << "\n--- TOGGLE FAVORIT ---" << endl;
                cout << "ID Foto: ";
                getline(cin, fotoId);
                
                galeri.toggleFavorit(fotoId);
                break;
            }
                
            case 5: { // Cari Item
                string keyword;
                cout << "\n--- CARI ITEM ---" << endl;
                cout << "Kata kunci: ";
                getline(cin, keyword);
                
                TreeNode* hasil = galeri.cariItem(keyword);
                if (hasil) {
                    cout << "\nDitemukan: ";
                    hasil->tampilkan();
                    cout << endl;
                    
                    char pilihan;
                    cout << "Lihat detail? (y/n): ";
                    cin >> pilihan;
                    cin.ignore();
                    
                    if (pilihan == 'y' || pilihan == 'Y') {
                        hasil->tampilkanDetail();
                    }
                } else {
                    cout << "Tidak ditemukan" << endl;
                }
                break;
            }
                
            case 6: { // Lihat Foto Favorit
                cout << "\n--- FOTO FAVORIT ---" << endl;
                vector<FotoNode*> favoritList = galeri.getFavorit();
                
                if (favoritList.empty()) {
                    cout << "Belum ada foto favorit" << endl;
                } else {
                    for (size_t i = 0; i < favoritList.size(); i++) {
                        cout << "\n" << i+1 << ". ";
                        favoritList[i]->tampilkan();
                        cout << endl;
                        favoritList[i]->tampilkanDetail();
                    }
                    cout << "\nTotal: " << favoritList.size() << " foto favorit" << endl;
                }
                break;
            }
                
            case 7: // Lihat Struktur
                galeri.tampilkanStruktur();
                break;
                
            case 8: { // Lihat Isi Album + Foto
                string albumId;
                cout << "\n--- LIHAT ISI ALBUM + FOTO ---" << endl;
                
                vector<AlbumNode*> albums = galeri.getDaftarAlbum();
                if (albums.empty()) {
                    cout << "Belum ada album. Buat album dulu!" << endl;
                    break;
                }
                
                cout << "Album yang tersedia:" << endl;
                for (auto album : albums) {
                    cout << "- " << album->nama << " (ID: " << album->id << ")" << endl;
                }
                
                cout << "\nAlbum ID: ";
                getline(cin, albumId);
                
                galeri.tampilkanIsiAlbum(albumId);
                break;
            }
                
            case 9: // Lihat Semua Foto
                galeri.tampilkanSemuaFoto();
                break;
                
            case 10: // Statistik
                galeri.tampilkanStatistik();
                break;
                
            case 11: { // Lihat Daftar Album
                cout << "\n--- DAFTAR ALBUM ---" << endl;
                vector<AlbumNode*> albums = galeri.getDaftarAlbum();
                
                if (albums.empty()) {
                    cout << "Belum ada album" << endl;
                } else {
                    for (size_t i = 0; i < albums.size(); i++) {
                        cout << i+1 << ". ";
                        albums[i]->tampilkan();
                        cout << endl;
                    }
                    cout << "\nTotal: " << albums.size() << " album" << endl;
                }
                break;
            }
                
            case 12: { // Tambah Tag ke Foto
                string fotoId, tag;
                cout << "\n--- TAMBAH TAG KE FOTO ---" << endl;
                cout << "ID Foto: ";
                getline(cin, fotoId);
                cout << "Tag: ";
                getline(cin, tag);
                
                galeri.tambahTagKeFoto(fotoId, tag);
                break;
            }
                
            case 13: { // Hapus Tag dari Foto
                string fotoId, tag;
                cout << "\n--- HAPUS TAG DARI FOTO ---" << endl;
                cout << "ID Foto: ";
                getline(cin, fotoId);
                cout << "Tag yang akan dihapus: ";
                getline(cin, tag);
                
                galeri.hapusTagDariFoto(fotoId, tag);
                break;
            }
                
            case 14: { // Cari Foto Berdasarkan Tag
                string tag;
                cout << "\n--- CARI FOTO BERDASARKAN TAG ---" << endl;
                
                vector<string> semuaTag = galeri.getSemuaTag();
                if (!semuaTag.empty()) {
                    cout << "Tag yang tersedia: ";
                    for (const string& t : semuaTag) {
                        cout << "#" << t << " ";
                    }
                    cout << endl;
                }
                
                cout << "Masukkan tag (tanpa #): ";
                getline(cin, tag);
                
                galeri.tampilkanFotoDenganTag(tag);
                break;
            }
                
            case 15: { // Lihat Semua Tag
                cout << "\n--- SEMUA TAG ---" << endl;
                vector<string> semuaTag = galeri.getSemuaTag();
                
                if (semuaTag.empty()) {
                    cout << "Belum ada tag yang dibuat" << endl;
                } else {
                    cout << "Daftar tag:" << endl;
                    for (size_t i = 0; i < semuaTag.size(); i++) {
                        cout << i+1 << ". #" << semuaTag[i] << endl;
                        
                        vector<FotoNode*> fotoDenganTag = galeri.cariFotoDenganTag(semuaTag[i]);
                        cout << "   (" << fotoDenganTag.size() << " foto)" << endl;
                    }
                    
                    char pilihan;
                    cout << "\nLihat foto dengan tag tertentu? (y/n): ";
                    cin >> pilihan;
                    cin.ignore();
                    
                    if (pilihan == 'y' || pilihan == 'Y') {
                        int tagNo;
                        cout << "Nomor tag: ";
                        cin >> tagNo;
                        cin.ignore();
                        
                        if (tagNo >= 1 && tagNo <= semuaTag.size()) {
                            galeri.tampilkanFotoDenganTag(semuaTag[tagNo - 1]);
                        } else {
                            cout << "Nomor tidak valid!" << endl;
                        }
                    }
                }
                break;
            }
                
            case 0:
                cout << "\nKeluar dari program..." << endl;
                break;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
        
        if (pilihan != 0) {
            tungguEnter();
        }
        
    } while (pilihan != 0);
    
    return 0;
}