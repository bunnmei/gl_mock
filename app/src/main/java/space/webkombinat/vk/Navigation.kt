package space.webkombinat.vk

import androidx.compose.foundation.background
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.navigationBars
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Icon
import androidx.compose.material3.NavigationBar
import androidx.compose.material3.NavigationBarItem
import androidx.compose.material3.Scaffold
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp
import androidx.navigation.NavGraph
import androidx.navigation.compose.NavHost
import androidx.navigation.compose.composable
import androidx.navigation.compose.rememberNavController

@Composable
fun Navigation(modifier: Modifier = Modifier) {

    var selectedItem by rememberSaveable { mutableStateOf(value = 0)}
    val navController = rememberNavController()
    val items = listOf(BtmNav.Camera, BtmNav.Settings)
    Scaffold(
        modifier = modifier.background(Color.Black.copy(0.0f)),
        bottomBar = {
            NavigationBar(
                modifier = modifier.navigationBarsPadding()
                    .height(60.dp)
            ) {
                items.forEachIndexed { i, item ->
                    NavigationBarItem(
                        selected = selectedItem == i,
                        onClick = {
                            selectedItem = i
                            navController.navigate(item.route)
                        },
                        icon = {
                            Icon(
                                imageVector = item.icon,
                                contentDescription = item.label
                            )
                        }
                    )
                }
            }
        }
    ){ padding -> // Scaffold

        NavHost(
            navController = navController,
            modifier = modifier.padding(padding)
                .background(Color.Black.copy(0.0f)),
            startDestination = BtmNav.Camera.route
        ) {
            composable(
                route =  BtmNav.Camera.route) {
                CameraView(modifier = modifier)
            }
            composable(BtmNav.Settings.route) {
                Settings(modifier = modifier)
            }
        }

    }
}