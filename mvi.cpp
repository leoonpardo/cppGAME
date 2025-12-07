#include <SFML/Graphics.hpp>
#include <vector> 
struct Block {
    sf::RectangleShape shape;
}; 
bool checkCollision(const sf::RectangleShape& a, const sf::RectangleShape& b){
    return a.getGlobalBounds().intersects(b.getGlobalBounds()); 
} 
int main(){
    sf::RenderWindow window(sf::VideoMode(800, 600), "juego pardo");
    window.setFramerateLimit(60); 
    sf::RectangleShape player(sf::Vector2f(40,40));
    player.setFillColor(sf::Color(76, 201,240)); 
    player.setPosition(0,300); 
    float vx = 0; 
    float vy = 0; 
    float speed = 200; 
    float gravity = 1100; 
    bool onGround = false; 
    std::vector<Block> blocks; 
    auto addBlock = [&](float x , float y , float w, float h, sf::Color c){
        Block b; 
        b.shape.setSize(sf::Vector2f(w, h)); 
        b.shape.setFillColor(c); 
        b.shape.setPosition(x, y); 
        blocks.push_back(b); 
    }; 
    addBlock(0, 560, 160, 40, sf::Color(38, 77, 0)); 
    addBlock(300,560,160, 40, sf::Color(38, 77, 0)); 
    addBlock(340,520,40, 40, sf::Color(78, 77, 0)); 
    addBlock(600,560,160, 40, sf::Color(38, 77, 0)); 
    addBlock(760,520,40, 80, sf::Color(77, 0, 25)); 
    while (window.isOpen()){
        sf::Event e; 
        while (window.pollEvent(e)){
            if (e.type == sf::Event::Closed) 
                window.close(); 
        } 
        vx = 0; 
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) vx = -speed; 
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) vx = speed; 
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && onGround){
        vy = -400; 
        onGround = false; 
    } 
    vy += gravity * (1.f / 60.f); 
    player.move(vx*(1.f/60.f), vy*(1.f/60.f)); 
    onGround = false; 
     
    for (int i = 0; i < blocks.size(); i++) {
        if (checkCollision(player, blocks[i].shape)) {
            if (i == 4) { // bloque especial
                player.setPosition(0, 300);
                vx = vy = 0;
            }
            sf::FloatRect pb = player.getGlobalBounds();
            sf::FloatRect bb = blocks[i].shape.getGlobalBounds();
            // Colisión desde arriba (suelo)
            if (pb.top + pb.height <= bb.top + 10) {
                player.setPosition(player.getPosition().x, bb.top - pb.height);
                vy = 0;
                onGround = true;
             
            }
            // Colisión lateral izquierda
            else if (pb.left < bb.left && pb.left + pb.width > bb.left && vy >= 0) {
                player.setPosition(bb.left - pb.width, player.getPosition().y);
                vx = 0;
                 
            }
            // Colisión lateral derecha
            else if (pb.left > bb.left && pb.left < bb.left + bb.width && vy >= 0) {
                player.setPosition(bb.left + bb.width, player.getPosition().y);
                vx = 0;
            }
            // Colisión desde abajo (techo)
            else if (pb.top < bb.top + bb.height && pb.top + pb.height > bb.top + bb.height) {
                player.setPosition(player.getPosition().x, bb.top + bb.height);
                vy = 0;
            }
        }
    }
        window.clear(sf::Color(27, 30 , 34)); 
        for(auto& b : blocks) window.draw(b.shape); 
        window.draw(player); 
        window.display(); 
    } 
    return 0; 
}
