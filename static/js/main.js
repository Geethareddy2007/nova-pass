// Nova Band - Main JavaScript functionality

document.addEventListener('DOMContentLoaded', function() {
    // Auto-hide flash messages after 5 seconds
    const flashMessages = document.querySelectorAll('.alert');
    flashMessages.forEach(function(message) {
        setTimeout(function() {
            message.style.opacity = '0';
            setTimeout(function() {
                message.remove();
            }, 300);
        }, 5000);
    });

    // Character counter for message textarea
    const messageTextarea = document.getElementById('content');
    if (messageTextarea) {
        const maxLength = 200; // Adjust based on OLED display capacity
        const counter = document.createElement('div');
        counter.className = 'text-white/60 text-sm mt-1 text-right';
        counter.textContent = `0/${maxLength} characters`;
        messageTextarea.parentNode.appendChild(counter);

        messageTextarea.addEventListener('input', function() {
            const length = this.value.length;
            counter.textContent = `${length}/${maxLength} characters`;
            
            if (length > maxLength * 0.9) {
                counter.className = 'text-yellow-400 text-sm mt-1 text-right';
            } else if (length > maxLength) {
                counter.className = 'text-red-400 text-sm mt-1 text-right';
            } else {
                counter.className = 'text-white/60 text-sm mt-1 text-right';
            }
        });
    }

    // Real-time message updates (optional - for future WebSocket implementation)
    function checkForNewMessages() {
        fetch('/api/messages')
            .then(response => response.json())
            .then(data => {
                // Update message count in navigation if needed
                const messageCount = data.length;
                console.log(`Active messages: ${messageCount}`);
            })
            .catch(error => {
                console.log('Error fetching messages:', error);
            });
    }

    // Check for new messages every 30 seconds
    setInterval(checkForNewMessages, 30000);

    // Smooth scrolling for better UX
    document.querySelectorAll('a[href^="#"]').forEach(anchor => {
        anchor.addEventListener('click', function (e) {
            e.preventDefault();
            const target = document.querySelector(this.getAttribute('href'));
            if (target) {
                target.scrollIntoView({
                    behavior: 'smooth',
                    block: 'start'
                });
            }
        });
    });

    // Form validation enhancement
    const forms = document.querySelectorAll('form');
    forms.forEach(form => {
        form.addEventListener('submit', function(e) {
            const requiredFields = form.querySelectorAll('[required]');
            let isValid = true;

            requiredFields.forEach(field => {
                if (!field.value.trim()) {
                    isValid = false;
                    field.classList.add('border-red-500');
                    field.classList.remove('border-white/20');
                } else {
                    field.classList.remove('border-red-500');
                    field.classList.add('border-white/20');
                }
            });

            if (!isValid) {
                e.preventDefault();
                alert('Please fill in all required fields.');
            }
        });
    });

    // Priority color coding for better visual feedback
    const prioritySelect = document.getElementById('priority');
    if (prioritySelect) {
        prioritySelect.addEventListener('change', function() {
            const priority = parseInt(this.value);
            const messageTextarea = document.getElementById('content');
            
            // Remove existing priority classes
            messageTextarea.classList.remove('border-red-500/50', 'border-yellow-500/50', 'border-blue-500/50');
            
            // Add appropriate priority class
            if (priority === 3) {
                messageTextarea.classList.add('border-red-500/50');
            } else if (priority === 2) {
                messageTextarea.classList.add('border-yellow-500/50');
            } else {
                messageTextarea.classList.add('border-blue-500/50');
            }
        });
    }
});

// Utility function for ESP32 developers
function getMessagesForESP32() {
    return fetch('/api/messages')
        .then(response => response.json())
        .then(data => {
            console.log('Messages for ESP32:', data);
            return data;
        })
        .catch(error => {
            console.error('Error fetching messages for ESP32:', error);
            return [];
        });
}

// Example ESP32 integration code (commented out)
/*
// ESP32 Arduino code example:
void fetchMessages() {
    HTTPClient http;
    http.begin("http://your-server-ip:5000/api/messages");
    int httpCode = http.GET();
    
    if (httpCode > 0) {
        String payload = http.getString();
        // Parse JSON and display on OLED
        displayMessages(payload);
    }
    http.end();
}
*/
