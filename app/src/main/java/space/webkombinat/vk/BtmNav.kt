package space.webkombinat.vk

import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.Camera
import androidx.compose.material.icons.filled.Settings
import androidx.compose.ui.graphics.vector.ImageVector

sealed class BtmNav(
    val route: String,
    val icon: ImageVector,
    val label: String
) {
    object Camera: BtmNav(route = "camera", icon = Icons.Default.Camera, label = "Camera")
    object Settings: BtmNav(route = "settings", icon = Icons.Default.Settings, label = "Settings")
}
